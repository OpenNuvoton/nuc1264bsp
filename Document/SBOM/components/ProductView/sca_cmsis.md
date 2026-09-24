# CMSIS Third-Party Component Description (for SCA / SBOM)

This document provides SBOM-ready metadata for the vendored Arm CMSIS component under `Library/CMSIS`.

## 1) Component Identity

- Component name (`name`): `CMSIS`
- Component type (`type`): `library`
- Manufacturer (`manufacturer.name`): `Arm Limited`
- Supplier (`supplier.name`): `Arm Limited`
- Version: `6.1.0`
- License: `Apache-2.0` (SPDX)
- Evidence path: `Library/CMSIS`
- Included top-level paths: `Core`, `CoreValidation`, `Documentation`, `Driver`, `RTOS2`

## 2) Evidence for Version and License

Primary evidence in this repository:

- `Library/CMSIS/Documentation/Doxygen/General/src/revision_history.md`
  - High-level overview of the CMSIS Base Software release history shows version `6.1.0`
- `Library/CMSIS/Core/Include/cmsis_version.h`
  - Header defines `__CM_CMSIS_VERSION_MAIN` (6U) and `__CM_CMSIS_VERSION_SUB` (1U)

## 3) License Handling Guidance

For CycloneDX output, use SPDX license ID directly:

- `licenses[0].license.id = Apache-2.0`

Also preserve upstream copyright and license headers in vendored source files.

## 4) Suggested CycloneDX Field Mapping

Recommended component fields:

- `type`: `library`
- `name`: `CMSIS`
- `version`: `6.1.0`
- `scope`: `required`
- `author`: `Arm Limited`
- `manufacturer.name`: `Arm Limited`
- `supplier.name`: `Arm Limited`
- `description`: `Arm CMSIS vendored in Library/CMSIS, including CMSIS-Core(M), CMSIS-Core(A), CMSIS-Driver, CMSIS-RTOS2 API headers, CoreValidation sources, and documentation.`
- `licenses[0].license.id`: `Apache-2.0`
- `properties`:
  - `src_path = Library/CMSIS`
  - `integration = vendored_source`
  - `cmsis_included_top_level_paths = Core; CoreValidation; Documentation; Driver; RTOS2`
  - `cmsis_package_version = 6.1.0`
  - `bsp:component-origin = third-party`
  - `bsp:component-source = Arm CMSIS`
  - `bsp:evidence-file = Document/SBOM/components/ProductView/sca_cmsis.json`
  - `bsp:evidence-path = Library/CMSIS`
  - `bsp:version-evidence = Library/CMSIS/Documentation/Doxygen/General/src/revision_history.md; Library/CMSIS/Core/Include/cmsis_version.h`

## 5) Suggested BOM-Ref and purl

Suggested values:

- `bom-ref`: `pkg:generic/cmsis@6.1.0?source=vendored&path=Library/CMSIS`
- `purl`: `pkg:generic/cmsis@6.1.0`
