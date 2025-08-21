//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SECTOR_SIZE 512
#define MAX_SECTORS 1024

typedef struct {
    uint8_t mbr[SECTOR_SIZE];
    uint8_t sectors[MAX_SECTORS][SECTOR_SIZE];
} disk_image;

typedef struct {
    uint8_t signature[4];
    uint32_t sector_count;
    uint8_t reserved[2];
    uint8_t media_descriptor;
    uint16_t sectors_per_cluster;
    uint16_t reserved_sectors;
    uint8_t fat_count;
    uint16_t sectors_per_fat;
    uint16_t root_directory_entries;
    uint16_t total_sectors_small;
    uint8_t media_descriptor2;
    uint16_t sectors_per_fat32;
    uint32_t sectors_per_track;
    uint32_t heads;
    uint32_t hidden_sectors;
    uint32_t sectors_large;
    uint8_t fs_type[8];
} boot_sector;

typedef struct {
    uint8_t name[11];
    uint8_t attributes;
    uint16_t reserved;
    uint16_t create_time_ms;
    uint16_t create_time;
    uint16_t create_date;
    uint16_t last_access_date;
    uint16_t file_cluster_low;
    uint16_t last_modified_time;
    uint16_t last_modified_date;
    uint32_t file_size;
} directory_entry;

void read_disk_image(disk_image *disk, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    fread(disk->mbr, SECTOR_SIZE, 1, fp);
    for (int i = 0; i < MAX_SECTORS; i++) {
        fread(disk->sectors[i], SECTOR_SIZE, 1, fp);
    }

    fclose(fp);
}

void print_mbr(disk_image *disk) {
    boot_sector *bs = (boot_sector *) disk->mbr;

    printf("Master Boot Record\n");
    printf("---------------------\n");
    printf("Signature: %.*s\n", 4, bs->signature);
    printf("Sector count: %u\n", bs->sector_count);
    printf("Reserved sectors: %u\n", bs->reserved_sectors);
    printf("Media descriptor: %u\n", bs->media_descriptor);
    printf("Sectors per cluster: %u\n", bs->sectors_per_cluster);
    printf("Reserved sectors (FAT32): %u\n", bs->reserved_sectors);
    printf("FAT count: %u\n", bs->fat_count);
    printf("Sectors per FAT: %u\n", bs->sectors_per_fat);
    printf("Root directory entries: %u\n", bs->root_directory_entries);
    printf("Total sectors (small): %u\n", bs->total_sectors_small);
    printf("Media descriptor (FAT32): %u\n", bs->media_descriptor2);
    printf("Sectors per FAT32: %u\n", bs->sectors_per_fat32);
    printf("Sectors per track: %u\n", bs->sectors_per_track);
    printf("Heads: %u\n", bs->heads);
    printf("Hidden sectors: %u\n", bs->hidden_sectors);
    printf("Sectors (large): %u\n", bs->sectors_large);
    printf("FS type: %.*s\n", 8, bs->fs_type);
}

void print_directory(disk_image *disk) {
    boot_sector *bs = (boot_sector *) disk->mbr;
    uint32_t root_directory_sector = bs->reserved_sectors + (bs->fat_count * bs->sectors_per_fat);
    uint8_t *sector = disk->sectors[root_directory_sector];

    printf("Root Directory\n");
    printf("---------------------\n");

    for (int i = 0; i < bs->root_directory_entries; i++) {
        directory_entry *de = (directory_entry *) (sector + (i * 32));

        if (de->name[0] == 0x00) {
            break;
        }

        printf("%.*s\n", 11, de->name);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <disk image>\n", argv[0]);
        return 1;
    }

    disk_image disk;
    read_disk_image(&disk, argv[1]);

    print_mbr(&disk);
    print_directory(&disk);

    return 0;
}