//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BOOT_MAGIC 0x5F484F4F  /* 'HOOF' */
#define BOOT_VERSION 0x0001  /* 0.1 */
#define BOOT_SIZE 0x1000  /* 1 KiB */
#define BOOT_SECTOR 1 /* 512 bytes */
#define BOOT_ENTRY 0 /* 0 bytes */

typedef struct {
    uint32_t magic;  /* Magic number */
    uint16_t version;  /* Version */
    uint16_t size;  /* Size */
    uint32_t entry;  /* Entry point */
} __attribute__((packed)) boot_header_t;

typedef struct {
    uint32_t address;  /* Address */
    uint32_t length;  /* Length */
} __attribute__((packed)) boot_entry_t;

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    boot_header_t header = {
        .magic = BOOT_MAGIC,
        .version = BOOT_VERSION,
        .size = BOOT_SIZE,
        .entry = BOOT_ENTRY,
    };

    boot_entry_t entry = {
        .address = 0x1000,  /* 4 KiB */
        .length = 0x1000,  /* 4 KiB */
    };

    fwrite(&header, sizeof(header), 1, file);
    fwrite(&entry, sizeof(entry), 1, file);

    uint8_t data[BOOT_SIZE - sizeof(header) - sizeof(entry)] = {0};
    fwrite(data, sizeof(data), 1, file);

    fclose(file);

    printf("Created boot image: %s\n", filename);

    return EXIT_SUCCESS;
}