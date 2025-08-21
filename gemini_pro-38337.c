//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: mind-bending
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

#ifdef __x86_64__
#define BOOT_SECTOR_SIZE 512
#define MBR_SIGNATURE 0xAA55
#define BOOT_SIZE 0x0040
#else
#error Unsupported platform
#endif

static void write_mbr(void)
{
    uint8_t mbr[BOOT_SECTOR_SIZE];
    memset(mbr, 0, BOOT_SECTOR_SIZE);

    mbr[0x1BE] = BOOT_SIZE;  // Size of boot sector in bytes
    mbr[0x1BF] = 0;          // No extended partition
    mbr[0x1C0] = 0x01;       // Active primary partition
    mbr[0x1C1] = 0x00;       // CHS start of primary partition
    mbr[0x1C2] = 0x01;
    mbr[0x1C3] = 0x00;
    mbr[0x1C4] = 0x00;       // LBA start of primary partition
    mbr[0x1C5] = 0x00;
    mbr[0x1C6] = 0x00;
    mbr[0x1C7] = 0x00;
    mbr[0x1C8] = 0x00;       // LBA size of primary partition
    mbr[0x1C9] = 0x00;
    mbr[0x1CA] = 0x00;
    mbr[0x1CB] = 0x00;
    mbr[0x1CD] = 0x27;       // Signature of primary partition
    mbr[0x1CE] = 0x20;
    mbr[0x1CF] = 0x01;
    mbr[0x1FE] = MBR_SIGNATURE;  // MBR signature

    memcpy((void*)0x7C00, mbr, BOOT_SECTOR_SIZE);
}

static void read_sector(uint8_t* buf, uint32_t lba)
{
    volatile uint8_t* bios_drive = (volatile uint8_t*)0x10000;
    bios_drive[0] = 0x02;                   // Read sectors command
    memcpy(&bios_drive[1], &lba, 4);       // LBA to read
    bios_drive[5] = 0x01;                   // Number of sectors to read
    bios_drive[6] = 0x00;
    bios_drive[7] = 0x20;                   // Interrupt on completion
    while (bios_drive[0x17] & 0x80);        // Wait for interrupt flag
    memcpy(buf, &bios_drive[0x180], BOOT_SECTOR_SIZE);
}

static void write_sector(uint8_t* buf, uint32_t lba)
{
    volatile uint8_t* bios_drive = (volatile uint8_t*)0x10000;
    bios_drive[0] = 0x03;                   // Write sectors command
    memcpy(&bios_drive[1], &lba, 4);       // LBA to write
    bios_drive[5] = 0x01;                   // Number of sectors to write
    bios_drive[6] = 0x00;
    bios_drive[7] = 0x20;                   // Interrupt on completion
    memcpy(&bios_drive[0x180], buf, BOOT_SECTOR_SIZE);
    while (bios_drive[0x17] & 0x80);        // Wait for interrupt flag
}

static void load_bootloader(void)
{
    uint8_t buf[BOOT_SECTOR_SIZE];

    write_mbr();
    read_sector(buf, 0);
    memcpy((void*)0x7C00, buf, BOOT_SECTOR_SIZE);
    ((void (*)())0x7C00)();
}

int main(void)
{
    load_bootloader();
    return 0;
}