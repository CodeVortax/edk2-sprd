#include <Library/BaseLib.h>
#include <Library/PlatformMemoryMapLib.h>

/*
 * Memory map for the Realme C51 (RMX3830) / Unisoc UMS9230 (QogirL6).
 *
 * Derived from the C51 stock vendor_boot DT reserved-memory nodes and the
 * live device /proc/iomem:
 *
 *   System RAM : 0x80000000 - 0x0FFF6FFFF and 0x100000000 - 0x17FFFEFFF (4 GB)
 *   reserved   : 0x80000000-0x80004FFF  0x82AE0000-0x82D5FFFF
 *                0x87000000-0x877FFFFF  0x87FFF000-0x882FFFFF
 *                0x88F00000-0x8DEFFFFF  0x8E000000-0x8E8FFFFF
 *                0x94100000-0x943FFFFF  0x9CAA8000-0x9DF40FFF (logo/U-Boot log)
 *                0xA0000000-0xA2316FFF  0xB0000000-0xB60FFFFF (SML/TOS/SH)
 *                0xFC800000-0xFF7FFFFF  0xFF830000-0xFFF6FFFF
 *                0xFFF70000-0xFFFBFFFF  0x17AF10000-0x17FFFEFFF
 *
 * The EDK2 private regions (FV, FD, stack, DXE heap) keep the same addresses
 * as the verified X6525 port so the FDF/DSC layout is unchanged.  The
 * framebuffer is the C51 logobuffer at 0x9CAA8000 (720x1600), not the X6525
 * 0x9E000000 one.
 */
static ARM_MEMORY_REGION_DESCRIPTOR_EX gDeviceMemoryDescriptorEx[] = {
    /* Name                     Address       Length        HobOption  ResourceAttribute    ArmAttributes
                                                                       ResourceType         MemoryType */

    /* Register regions (MMIO) */
    {"GICD",                    0x10000000,   0x00020000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"GICR",                    0x10040000,   0x00100000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AP_APB",                  0x20000000,   0x00010000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AP_CLK",                  0x20010000,   0x00010000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"UART0",                   0x200A0000,   0x00001000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"UART1/DEBUG",             0x200B0000,   0x00001000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"UART2",                   0x200C0000,   0x00001000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AP_I2C0_4",               0x200D0000,   0x00050000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AP_SPI3",                 0x20150000,   0x00001000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"SDIO0/SD",                0x201A0000,   0x00001000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"SDIO3/EMMC",              0x201D0000,   0x00001000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AP_I2C5_6",               0x20210000,   0x00020000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AP_AHB",                  0x20400000,   0x00010000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"APMA_DMA",                0x20410000,   0x00004000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"GPU_APB",                 0x23000000,   0x00020000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"GPU",                     0x23100000,   0x00100000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"DPU",                     0x31000000,   0x00010000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"DSI",                     0x31100000,   0x00001000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AGMA_DMA",                0x56580000,   0x00004000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AON_APB",                 0x64000000,   0x00010000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AON_CLK",                 0x64010000,   0x00010000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"PMU_APB",                 0x64020000,   0x00010000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AP_EIC_BANKS",            0x64100000,   0x00060000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AON_I2C",                 0x641A0000,   0x00001000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AP_GPIO",                 0x641B0000,   0x00010000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"ADI",                     0x64200000,   0x00100000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"AP_EFUSE",                0x643D0000,   0x00010000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"WATCHDOG",                0x644E0000,   0x00010000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"PINCTRL",                 0x64710000,   0x00010000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},
    {"USB",                     0x64900000,   0x00002000,   AddDev,    MMAP_IO, UNCACHEABLE, MmIO, NS_DEVICE},

    /* DDR Regions (0x80000000 - 0x17FFFEFFF, 4 GiB LPDDR4X) */
    {"Sysdump/DDRBist",         0x80000000,   0x00005000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"Low RAM",                 0x80005000,   0x02ADB000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"C51 reserved",            0x82AE0000,   0x00280000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"Low RAM 2",               0x82D60000,   0x029A0000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"Runtime Data",            0x85700000,   0x00080000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       RtData, WRITE_BACK_XN},
    {"Runtime Code",            0x85780000,   0x00080000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       RtCode, WRITE_BACK_XN},
    {"Main RAM 0",              0x85800000,   0x01800000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"WCN reserved (FW)",       0x87000000,   0x00800000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"Main RAM 0b",             0x87800000,   0x007FF000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"SP-DDR reserved (FW)",    0x87FFF000,   0x00300000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"Main RAM 0c",             0x88300000,   0x00C00000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"AudioDSP+CP (FW)",        0x88F00000,   0x05000000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"Main RAM 1a",             0x8DF00000,   0x00100000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"SIPC reserved (FW)",      0x8E000000,   0x00900000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"Main RAM 1b",             0x8E900000,   0x05800000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"Audio reserved (FW)",     0x94100000,   0x00400000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"Main RAM 2",              0x94500000,   0x085A8000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"FrameBuffer",             0x9CAA8000,   0x013D8000,   AddMem,    MEM_RES, WRITE_COMBINEABLE, Reserv, WRITE_THROUGH_XN},
    {"Pre-TKV RAM",             0x9DF41000,   0x01ABF000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"FV Region",               0x9F800000,   0x00400000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       BsData, WRITE_BACK_XN},
    {"UEFI FD",                 0x9FC00000,   0x00300000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       BsData, WRITE_BACK},
    {"SEC Heap",                0x9FF00000,   0x0008C000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       BsData, WRITE_BACK_XN},
    {"CPU Vectors",             0x9FF8C000,   0x00001000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       BsData, WRITE_BACK},
    {"MMU PageTables",          0x9FF8D000,   0x00003000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       BsData, WRITE_BACK_XN},
    {"UEFI Stack",              0x9FF90000,   0x00040000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       BsData, WRITE_BACK_XN},
    {"Free RSRV1",              0x9FFD0000,   0x00012000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"Capsule Header",          0x9FFE2000,   0x00001000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Reserv, UNCACHED_UNBUFFERED_XN},
    {"Free RSRV2",              0x9FFE3000,   0x0001C000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"Info Blk",                0x9FFFF000,   0x00001000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Reserv, WRITE_BACK_XN},
    {"C51 reserved 2",          0xA0000000,   0x02317000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"Main RAM 3",              0xA2317000,   0x0DCE9000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"SML reserved (EL3/ATF)",  0xB0000000,   0x00040000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"TOS reserved (Trusty)",   0xB0040000,   0x05FC0000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"SH reserved (FW)",        0xB6000000,   0x00100000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"Main RAM 3b",             0xB6100000,   0x01F00000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"DXE Heap",                0xB8000000,   0x16000000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"UEFI FD (High)",          0xCE000000,   0x02000000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       BsData, WRITE_BACK},
    {"RAM 3G",                  0xD0000000,   0x2C800000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"C51 reserved 3",          0xFC800000,   0x03000000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"RAM 3G b",                0xFF800000,   0x00030000,   AddMem,    SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"C51 reserved 4",          0xFF830000,   0x00740000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"RebootEscrow+Ramoops",    0xFFF70000,   0x00090000,   NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},
    {"RAM 4G",                  0x100000000,  0x7AF10000,   Mem4G,     SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"RAM 6G",                  0x100000000,  0xFFFFE000,   Mem6G,     SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"RAM 8G",                  0x100000000,  0x17FFFE000,  Mem8G,     SYS_MEM, SYS_MEM_CAP,       Conv,   WRITE_BACK_XN},
    {"C51 reserved above 4G",   0x17AF10000,  0x0050F0000,  NoHob,     MEM_RES, 0,                 Conv,   UNCACHEABLE},

    /* Terminator */
    {"Terminator", 0, 0, 0, 0, 0, 0, 0}
};

ARM_MEMORY_REGION_DESCRIPTOR_EX *GetPlatformMemoryMap()
{
  return gDeviceMemoryDescriptorEx;
}
