# Architecture and decision gates
Strata aims to support dense static opaque geometry with automatic cluster detail selection and bounded GPU memory. This initial reference is deliberately independent of Godot; it is not a virtual geometry renderer.

## Pipeline
GLB import -> material partition -> meshlets -> seam-safe hierarchical simplification with conservative error bounds -> versioned geometry pages -> CPU reference traversal -> GPU traversal/culling -> indirect draw -> native shading.
 
## Gate 0: evaluate
Pin Godot stable and meshoptimizer commits. Audit licences and build candidate implementations (Godotite, Likha, Nanite WebGPU) before adopting anything. Compare GDExtension RenderingDevice against custom engine module for native depth, materials and shadows. No final decision yet.

## Gate 1: first visible render
Import positions, normals, UVs and material IDs. Replace greedy reference with spatial meshlet clustering; add hierarchy, measured error and watertight cut validation. Render a static opaque GLB, debug cluster IDs and projected error. Compare to stock Godot.

## Gate 2: GPU
Conservative frustum/HZB culling, indirect draw, temporal stability. Test visibility, seams and material/shadow correctness. Add resident fallback and page streaming only after correctness.

## Benchmark protocol
Use owned or licensed synthetic fixtures. Fix hardware, driver, revision, camera, resolution and lighting; measure p50/p95/p99 CPU/GPU frame time, VRAM, source/rendered triangles, and image differences. Compare stock Godot both with and without its built-in LOD. A 10M source triangle scene at 60 FPS is a stretch target, not a result.

## Workstreams
Compiler/format, renderer integration, LOD error and seams, benchmark/CI, upstream licensing. Share versioned fixtures and interfaces; integrate in reviewable PRs. Mobile, skinning, GI, foliage and world streaming deferred.
