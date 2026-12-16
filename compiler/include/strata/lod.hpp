#pragma once
#include "strata/cluster.hpp"
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <vector>
#include <limits>

namespace strata {
// Reference tree, not a mesh simplifier. Each node refers to a complete
// representation of its region; children must collectively replace it.
// Bounds cover all descendants and error is in world-space units.
struct LodNode {
    Vec3 min{}, max{};
    double error = 0;
    std::vector<std::size_t> children;
};
struct View {
    Vec3 position{};
    double vertical_fov_radians = 1.0471975511965976;
    double viewport_height = 1080;
    double pixel_threshold = 2;
    double near_distance = 0.01;
};
inline void validate_hierarchy(const std::vector<LodNode>& nodes, std::size_t root) {
    if (root >= nodes.size()) throw std::invalid_argument("invalid root");
    std::vector<unsigned char> seen(nodes.size(), 0);
    std::vector<std::size_t> stack{root};
    seen[root] = 1;
    std::size_t count = 0;
    while (!stack.empty()) {
        const auto i = stack.back(); stack.pop_back();
        const auto& n = nodes[i]; ++count;
        if (!std::isfinite(n.error) || n.error < 0)
            throw std::invalid_argument("invalid error");
        for (int a = 0; a < 3; ++a)
            if (!std::isfinite(n.min[a]) || !std::isfinite(n.max[a]) || n.min[a] > n.max[a])
                throw std::invalid_argument("invalid bounds");
        for (auto c : n.children) {
            if (c >= nodes.size() || seen[c]) throw std::invalid_argument("invalid or shared child");
            const auto& child = nodes[c];
            if (child.error > n.error) throw std::invalid_argument("non-monotonic error");
            for (int a = 0; a < 3; ++a)
                if (child.min[a] < n.min[a] || child.max[a] > n.max[a])
                    throw std::invalid_argument("child outside parent bounds");
            seen[c] = 1; stack.push_back(c);
        }
    }
    if (count != nodes.size()) throw std::invalid_argument("unreachable node");
}
inline void validate_view(const View& v) {
    for (float x : v.position) if (!std::isfinite(x)) throw std::invalid_argument("invalid camera");
    if (!std::isfinite(v.vertical_fov_radians) || v.vertical_fov_radians <= 0 ||
        v.vertical_fov_radians >= 3.141592653589793 ||
        !std::isfinite(v.viewport_height) || v.viewport_height <= 0 ||
        !std::isfinite(v.pixel_threshold) || v.pixel_threshold <= 0 ||
        !std::isfinite(v.near_distance) || v.near_distance <= 0)
        throw std::invalid_argument("invalid projection");
}
// Radial distance approximation for CPU reference only. A production
// projection must account for view-space depth, off-axis geometry and
// instance transforms. Inside/near bounds forces refinement.
inline double projected_error_approx(const LodNode& n, const View& v) {
    double d2 = 0;
    for (int a = 0; a < 3; ++a) {
        double d = std::max({0.0, double(n.min[a])-v.position[a], double(v.position[a])-n.max[a]});
        d2 += d*d;
    }
    double d = std::sqrt(d2);
    if (d <= v.near_distance) return std::numeric_limits<double>::infinity();
    return n.error * (v.viewport_height / (2 * std::tan(v.vertical_fov_radians/2))) / d;
}
// Select exactly one node per root-to-leaf path. Unvalidated geometry
// coverage or seam correctness cannot be inferred from the tree alone.
inline std::vector<std::size_t> select_cut(const std::vector<LodNode>& nodes,
                                          std::size_t root, const View& view) {
    validate_hierarchy(nodes,root); validate_view(view);
    std::vector<std::size_t> stack{root}, cut;
    while (!stack.empty()) {
        auto i=stack.back(); stack.pop_back();
        const auto& n=nodes[i];
        if (n.children.empty() || projected_error_approx(n,view) <= view.pixel_threshold)
            cut.push_back(i);
        else for (auto it=n.children.rbegin(); it!=n.children.rend(); ++it) stack.push_back(*it);
    }
    return cut;
}
} // namespace strata
