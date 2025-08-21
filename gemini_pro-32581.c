//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define SECTOR_SIZE 512

typedef struct {
    uint8_t fat_type;
    uint16_t sectors_per_cluster;
    uint32_t reserved_sectors;
    uint8_t num_fats;
    uint16_t root_dir_entry_count;
    uint16_t total_sectors;
    uint16_t sectors_per_fat;
} boot_sector_t;

typedef struct {
    uint8_t filename[11];
    uint8_t attributes;
    uint8_t reserved;
    uint8_t creation_time_ms;
    uint16_t creation_time;
    uint16_t creation_date;
    uint16_t last_access_date;
    uint16_t first_cluster_high;
    uint16_t last_modification_time;
    uint16_t last_modification_date;
    uint16_t first_cluster_low;
    uint32_t filesize;
} directory_entry_t;

FILE *disk_image;
boot_sector_t boot_sector;

void read_boot_sector() {
    fseek(disk_image, 0, SEEK_SET);
    fread(&boot_sector, sizeof(boot_sector), 1, disk_image);
}

void read_directory(uint32_t cluster, uint32_t *next_cluster) {
    uint8_t buffer[SECTOR_SIZE];
    uint32_t sector = (boot_sector.reserved_sectors + (cluster - 2) * boot_sector.sectors_per_cluster);

    for (uint32_t i = 0; i < boot_sector.sectors_per_cluster; i++) {
        fseek(disk_image, SECTOR_SIZE * sector, SEEK_SET);
        fread(buffer, sizeof(buffer), 1, disk_image);

        for (uint32_t j = 0; j < SECTOR_SIZE; j += 32) {
            directory_entry_t *entry = (directory_entry_t *) &buffer[j];
            if (entry->filename[0] == 0x00) {
                return;
            } else if (entry->filename[0] == 0xE5) {
                continue;
            } else if (entry->attributes & 0x0F == 0x0F) {
                continue;
            } else if (entry->attributes & 0x10) {
                uint32_t cluster_high = entry->first_cluster_high;
                uint32_t cluster_low = entry->first_cluster_low;
                uint32_t new_cluster = (cluster_high << 16) | cluster_low;
                read_directory(new_cluster, next_cluster);
            } else {
                char filename[13];
                strncpy(filename, entry->filename, 11);
                filename[11] = '\0';
                if (entry->attributes & 0x08) {
                    strcat(filename, ".DIR");
                }
                printf("%s (%d bytes)\n", filename, entry->filesize);
            }
        }

        sector++;
    }

    *next_cluster = 0xFFFFFFFF;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <disk image>\n", argv[0]);
        return 1;
    }

    disk_image = fopen(argv[1], "rb");
    if (disk_image == NULL) {
        printf("Error: could not open disk image\n");
        return 1;
    }

    read_boot_sector();

    uint32_t next_cluster;
    read_directory(2, &next_cluster);

    fclose(disk_image);
    return 0;
}