#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <utility>

namespace strata {
using Index = std::uint32_t;
using Vec3 = std::array<float, 3>;
struct Triangle { std::array<Index, 3> vertices; Index material; };
struct Cluster {
    std::vector<Index> vertices;
    std::vector<std::array<Index, 3>> triangles;
    Index material = 0;
    Vec3 min{}, max{};
};

// Deterministic greedy reference; source order is preserved.
// A cluster stores local indices into a global vertex remap.
inline std::vector<Cluster> partition(
    const std::vector<Vec3>& positions, const std::vector<Triangle>& input,
    std::size_t max_vertices = 64, std::size_t max_triangles = 124) {
    if (max_vertices < 3 || max_vertices > std::numeric_limits<Index>::max() ||
        max_triangles == 0) throw std::invalid_argument("invalid cluster limits");
    std::vector<Cluster> result;
    Cluster current;
    auto flush = [&] {
        if (!current.triangles.empty()) {
            result.push_back(std::move(current));
            current = Cluster{};
        }
    };
    for (const auto& t : input) {
        for (auto id : t.vertices) {
            if (id >= positions.size()) throw std::out_of_range("vertex index");
            for (auto v : positions[id]) if (!std::isfinite(v))
                throw std::invalid_argument("non-finite position");
        }
        std::vector<Index> missing;
        for (auto id : t.vertices) {
            if (std::find(current.vertices.begin(), current.vertices.end(), id) == current.vertices.end() &&
                std::find(missing.begin(), missing.end(), id) == missing.end())
                missing.push_back(id);
        }
        if (!current.triangles.empty() &&
            (current.material != t.material ||
             current.triangles.size() >= max_triangles ||
             missing.size() > max_vertices - current.vertices.size())) flush();
        current.material = t.material;
        std::array<Index, 3> local{};
        for (std::size_t i = 0; i < 3; ++i) {
            auto id = t.vertices[i];
            auto it = std::find(current.vertices.begin(), current.vertices.end(), id);
            if (it != current.vertices.end()) {
                local[i] = static_cast<Index>(it - current.vertices.begin());
                continue;
            }
            const auto& p = positions[id];
            if (current.vertices.empty()) current.min = current.max = p;
            else for (std::size_t axis = 0; axis < 3; ++axis) {
                current.min[axis] = std::min(current.min[axis], p[axis]);
                current.max[axis] = std::max(current.max[axis], p[axis]);
            }
            local[i] = static_cast<Index>(current.vertices.size());
            current.vertices.push_back(id);
        }
        current.triangles.push_back(local);
    }
    flush();
    return result;
}
} // namespace strata
