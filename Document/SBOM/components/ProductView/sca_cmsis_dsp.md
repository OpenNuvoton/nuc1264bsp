# CMSIS-DSP Third-Party Component Description (for SCA / SBOM)

This document provides SBOM-ready metadata for the vendored Arm CMSIS-DSP component under `Library/CMSIS-DSP`.

## 1) Component Identity

- Component name (`name`): `CMSIS-DSP`
- Component type (`type`): `library`
- Manufacturer (`manufacturer.name`): `Arm Limited`
- Supplier (`supplier.name`): `Arm Limited`
- Version: `1.10.0`
- License: `Apache-2.0` (SPDX)
- Evidence path: `Library/CMSIS-DSP`

## 2) Evidence for Version and License

Primary evidence in this repository:

- `Library/CMSIS-DSP/Include/arm_math.h`
  - Header defines `@version V1.10.0`
- `Library/CMSIS-DSP/LICENSE`
  - Apache License Version 2.0

## 3) Suggested CycloneDX Field Mapping

Recommended component fields:

- `type`: `library`
- `name`: `CMSIS-DSP`
- `version`: `1.10.0`
- `scope`: `required`
- `author`: `Arm Limited`
- `manufacturer.name`: `Arm Limited`
- `supplier.name`: `Arm Limited`
- `licenses[0].license.id`: `Apache-2.0`
- `properties`:
  - `src_path = Library/CMSIS-DSP`
  - `integration = vendored_source`
  - `cmsis_dsp_package_version = 1.10.0`
  - `bsp:component-origin = third-party`
  - `bsp:component-source = Arm CMSIS-DSP`
  - `bsp:evidence-file = Document/SBOM/components/ProductView/sca_cmsis_dsp.json`
  - `bsp:evidence-path = Library/CMSIS-DSP`
  - `bsp:version-evidence = Library/CMSIS-DSP/Include/arm_math.h`

## 4) Suggested BOM-Ref and purl

- `bom-ref`: `pkg:generic/cmsis-dsp@1.10.0?source=vendored&path=Library/CMSIS-DSP`
- `purl`: `pkg:generic/cmsis-dsp@1.10.0`
