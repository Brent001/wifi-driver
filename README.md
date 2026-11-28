# PrimeOS Classic 0.6.1 — COMFAST CF-940AX build kit

Target: PrimeOS Classic, kernel `4.9.194-primeos+`, i686 (32-bit x86), AIC8800FC / COMFAST CF-940AX (USB storage ID `a69c:5721`).

## CI status and kernel metadata

The supplied build metadata has been recovered. `kernel-metadata/Module.symvers` contains the exported-symbol CRC table extracted from the supplied PrimeOS kernel image. `kernel-metadata/primeos-config.fragment` contains the build-critical settings recovered from the supplied `/proc/config.gz`.

The complete `primeos-config.gz` is retained with the original uploaded build archive and can be added at that path later. The workflow uses it automatically when present. Until then, it uses the recovered build-critical fragment over Linux `i386_defconfig` and marks the output as a candidate build.

## Important compatibility limitation

PrimeOS's unpublished local kernel source patches are not available. CI builds against upstream stable Linux v4.9.194, applies the recovered PrimeOS symbol CRC table, and verifies the resulting module vermagic is `4.9.194-primeos+`. This does **not** prove that the modules will load or work on the machine. Do not force-load a module if the kernel reports `invalid module format`, symbol-version disagreement, or a kernel oops.

## Files

- `.github/workflows/build-driver.yml` — GitHub Actions build
- `kernel-metadata/Module.symvers` — recovered PrimeOS symbol CRCs
- `kernel-metadata/primeos-config.fragment` — recovered kernel build-critical config
- `scripts/install-primeos.sh` — root-only installer with a kernel-release guard
- `scripts/aic-eject.c` — ejects only the matching AIC mass-storage device

## Build

Push to `main` or run the workflow manually from the Actions tab. If successful, download the `primeos-aic8800-driver` artifact.

## Installation precautions

Keep a system backup/recovery USB. The installer checks the running kernel before copying anything. The package is not yet verified on the target machine.

USB mode sequence: the adapter initially appears as storage device `a69c:5721`; after loading the firmware helper and function driver, the installer invokes the eject helper to trigger USB re-enumeration.
