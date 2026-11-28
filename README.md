# PrimeOS Classic 0.6.1 — COMFAST CF-940AX build kit

Target: PrimeOS Classic, kernel `4.9.194-primeos+`, i686 (32-bit x86), AIC8800FC / COMFAST CF-940AX (USB storage ID `a69c:5721`).

## Build status

This repository contains the build workflow and installer sources. The two required recovered kernel metadata files from the original archive — `kernel-metadata/Module.symvers` and `kernel-metadata/primeos-config.gz` — are not included in this initial GitHub upload. The workflow requires both and will stop until they are added at those exact paths. They are essential for matching the PrimeOS kernel ABI.

The workflow builds candidate modules against upstream Linux v4.9.194 with the PrimeOS configuration and symbol CRCs. This is not the unpublished PrimeOS kernel source tree, so a successful build is still a candidate and must be tested carefully.

## Files

- `.github/workflows/build-driver.yml` — GitHub Actions build
- `scripts/install-primeos.sh` — root-only installer with a kernel-release guard
- `scripts/aic-eject.c` — ejects only the matching AIC mass-storage device

## Complete the repository

Add the two metadata files from the supplied archive:
- `kernel-metadata/Module.symvers`
- `kernel-metadata/primeos-config.gz`

Then push to `main` or run the workflow manually from the Actions tab. Download the `primeos-aic8800-driver` artifact only if the build succeeds.

## Installation precautions

Keep a system backup/recovery USB. Do not force-load modules if the kernel reports `invalid module format`, symbol-version disagreement, or a kernel oops. The package is not yet verified on the target machine.

USB mode sequence: the adapter initially appears as storage device `a69c:5721`; after loading the firmware helper and function driver, the installer invokes the eject helper to trigger USB re-enumeration.
