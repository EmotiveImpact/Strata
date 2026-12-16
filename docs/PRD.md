# Strata product requirements and engineering mandate
Status: approved direction; implementation incomplete. Working name Strata.
## Vision
Enable Godot creators to import dense static opaque assets and render them with automatic fine-grained detail selection and bounded geometry memory, retaining native materials, lights and shadows. Deliver measurable improvements versus stock Godot at equivalent image quality. Independent implementation, not a port of Unreal proprietary code.
## Users and journey
Environment artist imports GLB, selects Strata conversion in editor, sees actionable import diagnostics, previews geometry/error/residency, uses the resulting node in ordinary scenes, exports a supported desktop build. Programmer controls quality budget and streaming memory, sees profiler statistics, switches to stock fallback if unavailable. No hand-authored LODs required for supported geometry.
## Release scope
V1 targets pinned Godot 4 stable desktop Forward+; Windows/Linux Vulkan first, macOS validated independently. Static opaque indexed triangles, multiple material slots, UVs/normals/tangents, transforms, instances, native shadows and lighting. Unsupported materials/assets must be rejected clearly or routed to stock mesh rendering. No mobile, deformation, foliage, transparent materials, GI replacement or proprietary assets required.
## Functional requirements
FR1: Offline deterministic GLB compiler with limits, material preservation, spatial meshlets, seam-aware simplification, measured conservative errors, cluster hierarchy and versioned page format. Preserve source mesh and importer cache keys.
FR2: CPU reference traversal selects complete non-overlapping hierarchy cuts with projected pixel error, conservative bounds, stable transitions and diagnostics. Validate generated topology/seams, not just tree shape.
FR3: Godot integration: import resource/node, native materials, lighting and shadow pass correctness, transforms and instance handling. Compare a GDExtension prototype to renderer module; use smallest viable engine modification. Pin upstream commits/licences and document choice before coupling.
FR4: GPU-driven traversal, frustum/conservative occlusion, indirect draw and synchronization. Match reference results on deterministic fixtures; use conservative fallback on visibility uncertainty, camera teleport, overflow and unsupported features.
FR5: Paged geometry: compressed payloads, range-checked decoding, bounded memory, async reads/uploads, residency requests with priorities, coarse resident fallback and eviction safety. No missing visible geometry on cache misses.
FR6: Editor conversion UI, diagnostics and debug overlay (cluster ID, error, level, residency, rendered/source triangles, CPU/GPU timing). Export pipeline and installation/build documentation.
FR7: Benchmark harness: identical scene, materials, camera, resolution and quality for stock Godot (with and without built-in LOD) and Strata; record p50/p95/p99 CPU/GPU time, VRAM, visible triangles, load time and image error. Include camera teleports and cache pressure.
## Delivery gates
G0: reproducible Godot builds, upstream licence register, architecture decision record, baseline test hardware/results.
G1: static asset import, valid hierarchy, CPU reference cut, visible native Godot render, automated geometry and seam checks.
G2: GPU visibility/indirect drawing, parity with CPU reference, native opaque materials/shadows, no missing geometry in stress scenes.
G3: streaming under configurable memory budget, fallback, corrupt-file tests, deterministic replay and no leaks.
G4: editor and export workflow, clean installs, native compatibility; test supported OS/GPU combinations and unsupported fallback.
G5: real scene pilot (owned/licensed assets), documented performance/quality comparison, packaging and release notes. Release only if all mandatory gates pass.
## Quantitative targets (provisional, not measured)
1080p/60 FPS on declared reference desktop hardware; 10M source triangles first stretch target, 100M streamed later. Target <=2 px projected geometric error; report image metrics and visually inspect silhouettes, seams, shadows. Aim for >=25% p95 GPU frame-time reduction versus stock LOD on at least one genuinely geometry-bound scene at matched quality; establish honest baselines before changing targets. No claim of general speedup or arbitrary hardware support.
## Engineering operating rules
Own routine technical decisions. Use reviewable branches, test-first changes, concise ADRs for irreversible architecture choices, no force pushes or secret/private asset commits. Verify CI at exact SHA, don't label unexecuted tests passing. Prefer reproducible small milestones over sweeping rewrites. Keep original source and third-party licence selection explicit; no new external dependencies before review of licence and maintenance. Escalate only blocked permissions, spending, destructive changes, unresolved legal decisions or hardware access; do not ask for routine approvals.
## Work packages
A compiler and fixtures; B hierarchy and error; C Godot integration; D GPU traversal and drawing; E streaming and compression; F editor and export; G benchmarks/CI. A/B/G proceed independently first with shared contract; C owns engine integration; D/E depend on correct reference and interface. Keep integrations sequential to prevent overlapping renderer edits.
## Completion evidence
Release artefacts, source commit, supported hardware matrix, reproducible test/benchmark scripts, actual screenshots/video and raw logs, known limitations, licence notices, installation/rollback instructions. No production-ready label based on source alone. Future Radiance/Umbra/Canopy/Atlas/Persona are separate initiatives, deferred until Strata is validated.
