# Realme C51 (RMX3830) EDK2 port

UEFI firmware for the Realme C51 (RMX3830), Unisoc UMS9230 ("hulk" board,
QogirL6 platform family), derived from the verified Infinix Smart 8 (X6525)
port in this tree.

## Device facts

| Item | Value |
|---|---|
| Device | Realme C51, model RMX3830, board `ums9230_hulk` |
| SoC | Unisoc UMS9230 / UMS9230H (Tiger T612 class), qogirl6 family |
| CPU | 8 cores: 2x Cortex-A75 + 6x Cortex-A55 |
| RAM | 4 GB LPDDR4X (3.85 GB visible), `0x80000000`-`0x17FFFEFFF` |
| PMIC | SC2730 on SPI4 ADI |
| Storage | eMMC at `0x201D0000` (SDHCI), A/B slots |
| Display | 720x1600 MIPI DSI, LK logobuffer at `0x9CAA8000` (size `0x13D8000`) |
| Keys | Power: PMIC EIC1, Vol+: PMIC EIC4, Vol-: AP GPIO124 |
| Touch | FocalTech FT8057P on SPI3, IRQ AP GPIO144, reset AP GPIO146 |
| Charger | SGM41512 on I2C2 (`0x6b`), IRQ AP GPIO133 |
| UART | UART1 `0x200B0000`, stock console `921600n8` |
| Boot header | Android v4, pagesize 4096 |

Sources: stock `vendor_boot.img` DT at `/storage/emulated/0/Compressed/stock/`,
live `/proc/iomem`, and `CodeVortax/kernel-port` device facts.

## Layout

| Path | Purpose |
|---|---|
| `configs/devices/rmx3830.conf` | build device selector (`--device rmx3830`) |
| `Platform/Realme/ums9230/rmx3830/rmx3830.dsc` | platform DSC: PCDs, libraries |
| `Platform/Realme/ums9230/rmx3830/rmx3830.fdf.inc` | per-device FV content |
| `Platform/Realme/ums9230/rmx3830/startup.nsh` | UEFI shell diagnostics |
| `Platform/Realme/ums9230/rmx3830/Drivers/SprdButtonDxe` | volume/power keys |
| `Platform/Realme/ums9230/rmx3830/Library/PlatformMemoryMapLib` | C51 memory map |
| `.github/workflows/rmx3830.yml` | CI: RELEASE + DEBUG boot images |

## Build

Local (needs an AArch64 cross toolchain and the edk2 submodules):

```sh
./build.sh --device rmx3830 --release RELEASE
```

CI builds on push to the `rmx3830` branch and uploads
`edk2-rmx3830-RELEASE` / `edk2-rmx3830-DEBUG` artifacts containing
`boot-rmx3830-<MODE>.img` and the raw `uefi-rmx3830-<MODE>-kernel`.

## Flash (only after reading this)

The image is a standard Android header-v4 `boot` image. It can be flashed to
`boot_a` or `boot_b` with fastboot (or dd via root). Keep a stock image at hand
and remember `fastboot --set-active=a|b` to switch slots.

## Status

- Memory map and platform scaffolding are derived from verified data, but the
  firmware itself has **not been boot-tested on the C51 yet**.
- Display assumes the LK handoff framebuffer is 32 bpp ARGB8888 at
  `0x9CAA8000`; if colors are wrong, a 24 bpp scanout path is the next step.
- Touch (FT8057P) is not ported yet.
