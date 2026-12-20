[Defines]
  VENDOR_NAME                    = Realme
  PLATFORM_NAME                  = rmx3830
  PLATFORM_GUID                  = CA02E1DC-2FB7-400B-88A8-E64F8D9F7F5E
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010019
  OUTPUT_DIRECTORY               = Build/$(PLATFORM_NAME)
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = DEBUG|RELEASE
  SKUID_IDENTIFIER               = DEFAULT
  FLASH_DEFINITION               = Platform/Spreadtrum/ums9230/ums9230.fdf
  DEVICE_DXE_FV_COMPONENTS       = Platform/Realme/ums9230/rmx3830/rmx3830.fdf.inc

!include Platform/Spreadtrum/ums9230/ums9230.dsc

[BuildOptions.common]
  GCC:*_*_AARCH64_CC_FLAGS = -DENABLE_SIMPLE_INIT -DLOW_RAM

[PcdsFixedAtBuild.common]
  # 720 x 1600 MIPI DSI panel.  The stock Realme/Unisoc LK already brings the
  # panel up and leaves the DPU scanning out the reserved logobuffer at
  # 0x9CAA8000 (see /reserved-memory/logobuffer in the stock vendor_boot DT).
  gSprdTokenSpaceGuid.PcdMipiFrameBufferAddress|0x9CAA8000
  gSprdTokenSpaceGuid.PcdMipiFrameBufferWidth|720
  gSprdTokenSpaceGuid.PcdMipiFrameBufferHeight|1600

  gRenegadePkgTokenSpaceGuid.PcdDeviceVendor|"Realme"
  gRenegadePkgTokenSpaceGuid.PcdDeviceProduct|"C51"
  gRenegadePkgTokenSpaceGuid.PcdDeviceCodeName|"RMX3830"

  gSprdTokenSpaceGuid.PcdMipiDisplayInitialized|TRUE

[LibraryClasses.common]
  # RMX3830 specific memory map (Realme C51 reserved-memory layout).
  PlatformMemoryMapLib|Platform/Realme/ums9230/rmx3830/Library/PlatformMemoryMapLib/PlatformMemoryMapLib.inf
