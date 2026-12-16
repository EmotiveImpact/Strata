# Strata
Experimental virtualised geometry technology for Godot.

**Status:** CPU reference foundation, not a working Nanite replacement or Godot renderer yet.

## Build
Requires CMake 3.20+ and a C++17 compiler.
```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The initial compiler partitions indexed triangles into bounded clusters, preserves triangle order and material IDs, calculates bounds and rejects invalid input. It deliberately uses a simple greedy reference algorithm, not optimised meshlets.

## Roadmap
1. Evaluate upstream Godot and meshoptimizer revisions and licences; choose extension vs renderer module.
2. Import GLB and generate spatially coherent meshlets and seam-safe hierarchical simplification.
3. CPU projected-error traversal, then native Godot Forward+ rendering and visual comparison.
4. GPU-driven culling and indirect draw.
5. Compressed page streaming with resident fallback.

The CPU LOD reference validates a supplied tree and selects a complete root-to-leaf cut using an approximate projected error. It does not generate simplified meshes or prove seam correctness.

See the [product requirements](docs/PRD.md), [agent instructions](AGENTS.md) and [architecture](docs/architecture.md) for acceptance gates and constraints. No licence for original project code has yet been selected; no third-party code or assets are vendored.
