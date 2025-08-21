//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define SECTOR_SIZE 512
#define FAT_ENTRY_SIZE 32
#define FAT_ENTRY_COUNT 4096
#define FAT_SECTOR_COUNT 8

typedef struct {
    uint32_t next_cluster;
    uint8_t reserved;
    uint8_t create_time_tenth_of_second;
    uint16_t create_time;
    uint16_t create_date;
    uint16_t last_access_date;
    uint16_t first_cluster_high;
    uint16_t last_modification_time;
    uint16_t last_modification_date;
    uint16_t first_cluster_low;
    uint32_t file_size;
} fat_entry_t;

typedef struct {
    uint8_t boot_sector[SECTOR_SIZE];
    uint8_t fat[FAT_SECTOR_COUNT * SECTOR_SIZE];
    uint8_t root_directory[SECTOR_SIZE];
} boot_sector_t;

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("Open");
        return EXIT_FAILURE;
    }

    boot_sector_t boot_sector;
    if (read(fd, &boot_sector, sizeof(boot_sector)) != sizeof(boot_sector)) {
        perror("Read");
        return EXIT_FAILURE;
    }

    uint8_t *fat = boot_sector.fat;
    uint8_t *root_directory = boot_sector.root_directory;

    // Loop through the FAT entries
    for (int i = 0; i < FAT_ENTRY_COUNT; i++) {
        fat_entry_t fat_entry;
        memcpy(&fat_entry, fat + i * FAT_ENTRY_SIZE, FAT_ENTRY_SIZE);

        // Check if the FAT entry is valid
        if (fat_entry.next_cluster == 0x00) {
            continue;
        }

        // Check if the FAT entry is a file
        if (fat_entry.next_cluster < 0x0002) {
            continue;
        }

        // Check if the FAT entry is a directory
        if (fat_entry.next_cluster >= 0x0002 && fat_entry.next_cluster < 0x00ff0) {
            continue;
        }

        // Check if the FAT entry is a long filename
        if (fat_entry.next_cluster >= 0x00ff0 && fat_entry.next_cluster < 0x00fff0) {
            continue;
        }

        // Print the file name
        printf("%s\n", root_directory + i * 32);
    }

    close(fd);
    return EXIT_SUCCESS;
}