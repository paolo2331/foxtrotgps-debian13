# FoxtrotGPS Debian 13 port plan

## Project goal

Maintain a Debian 13 compatible port of FoxtrotGPS that preserves useful upstream behavior, builds reproducibly from source, and installs and removes as a native Debian package.

This repository is a downstream fork/port of FoxtrotGPS. Keep upstream attribution and license notices, identify the exact upstream baseline, and make downstream changes easy to review. Preserve upstream licensing and per-file copyright information when importing source.

## Working principles

- Establish and record the precise upstream source version or revision before porting. Prefer an official release or Debian source package with verifiable provenance; record its source URL, version/revision, and checksum where available.
- Keep a clear distinction between imported upstream code and Debian 13 port changes. Do not silently drop copyright or license notices.
- Preserve existing user-visible behavior unless compatibility requires a change or the change is explicitly planned and documented.
- Make changes in small, reviewable commits. Keep each commit focused and explain compatibility decisions in its message.
- Build and run checks in Debian 13. Do not claim compatibility based only on another distribution or an older Debian release.
- Do not add credentials, local machine configuration, generated build output, or downloaded binaries to the repository.

## Selected upstream baseline

**Decision:** use FoxtrotGPS upstream Bazaar revision 332, version `1.2.2+bzr332`, from Ubuntu Noble's `foxtrotgps 1.2.2+bzr332-1build4` source package. The exact archive provenance, SHA-256 values, license details, existing packaging notes, and baseline build/test results are recorded in [UPSTREAM.md](UPSTREAM.md).

**Benefit:** this is a pinned, independently packaged snapshot one Bazaar revision newer than Debian Bookworm's `1.2.2+bzr331-1`. Its source package provides existing Debian-family packaging and copyright metadata to inspect as references.

**Trade-off:** the newer revision does not solve the Debian 13 compatibility problem. The package still depends on GTK 2 and libglade, and the old packaging targets a system where those dependencies are available. Treat that packaging as reference material, not ready-to-use Debian 13 packaging.

**Baseline findings:** the source builds in Ubuntu 24.04 when prepared with the package's local documentation links. Upstream has no functional tests; this branch adds four converter regression cases to `make check`. On Debian 13, configure fails because `libglade2-dev` is unavailable. The port must replace the libglade dependency and keep the regression suite passing.

## Porting phases

### 1. Establish the upstream baseline

- Obtain the selected FoxtrotGPS source snapshot and verify its provenance.
- Inspect its build system, source layout, runtime dependencies, bundled assets, translations, tests, and existing Debian packaging.
- Record upstream version/revision, license and copyright details, and the intended relationship to upstream in the README or a provenance note.
- Compare upstream dependency/build requirements with Debian 13 availability before choosing migration work.

**Exit condition:** the repository contains an attributable, license-complete upstream baseline and a written dependency/build gap list.

### 2. Define the Debian 13 compatibility target

- Confirm supported Debian 13 architectures and intended installation/runtime environment.
- Inventory obsolete or unavailable dependencies and APIs, especially the UI description/loading approach and GTK stack.
- For each compatibility gap, choose the smallest maintainable replacement available in Debian 13. If replacing libglade with GtkBuilder, first determine the target GTK version and migration scope from the actual source; document any behavior or UI changes.
- Identify external services and optional integrations (maps, routing, geocoding, GPS, Bluetooth, and photo geotagging) and separate required from optional dependencies.

**Exit condition:** a compatibility matrix lists each dependency/API, Debian 13 status, selected approach, and impact.

### 3. Make the source build on Debian 13

- Update build-system checks, compiler flags, dependency declarations, and source compatibility issues needed for the chosen Debian 13 stack.
- Port obsolete UI resources and callbacks where required, preserving existing workflows and usability on small screens.
- Update runtime dependency detection and optional-feature handling so missing optional integrations do not prevent the core application from starting.
- Keep changes localized and document non-obvious compatibility shims.

**Exit condition:** a clean source build succeeds in a Debian 13 environment, and the application launches with its core UI.

### 4. Package for Debian

- Add or update Debian packaging metadata, including source format, control dependencies, rules, changelog, copyright, and install files as appropriate.
- Ensure package dependencies match actual runtime/build needs and use Debian policy conventions.
- Build a binary package from a clean source tree and verify install, launch, upgrade/replace behavior where applicable, and clean removal.
- Check that the package installs application data, desktop integration, icons, translations, and documentation in standard locations.

**Exit condition:** Debian package builds cleanly and installs/removes successfully on Debian 13.

### 5. Verify behavior and document the port

- Add or adapt automated checks for build configuration, parsing/conversion utilities, and other testable core behavior.
- Run available checks plus focused manual checks for startup, map display, GPS input, track recording/import/export, POIs/waypoints, and in-scope optional integrations.
- Document build prerequisites, package build/install steps, supported features, known limitations, and how to report port-specific issues.
- Review the final change set for licensing/provenance, unintended upstream behavior changes, packaging quality, and generated files.

**Exit condition:** documented Debian 13 build/package instructions and a verification record describe what passed and what remains unsupported.

## Suggested commit sequence

1. Import the verified upstream source baseline with complete upstream license/copyright notices and provenance.
2. Add the Debian 13 compatibility matrix and update build dependencies/configuration.
3. Port the UI/resource loading and related APIs, if required by the selected target stack.
4. Fix remaining compile/runtime compatibility issues in focused commits.
5. Add or complete Debian packaging.
6. Expand regression coverage, verification notes, and user-facing port documentation as the Debian 13 changes land.

If source import and planning are intentionally combined into a single first code commit, keep that commit limited to the upstream baseline, this plan, provenance, and only the minimal changes needed to make the baseline build. Avoid combining a broad UI rewrite and packaging overhaul into an opaque initial import.

## Completion criteria

The port is ready for its first release when:

- the exact upstream baseline and downstream relationship are documented;
- licensing and copyright notices are preserved;
- source and Debian package builds succeed on Debian 13;
- core application workflows are verified;
- optional feature limitations are documented; and
- another contributor can reproduce the build from the documented instructions.
