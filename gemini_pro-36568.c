//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SECTOR_SIZE 512

// Structure representing a FAT16 boot sector
typedef struct {
    uint16_t bytes_per_sector;
    uint8_t sectors_per_cluster;
    uint16_t reserved_sectors;
    uint8_t number_of_fats;
    uint16_t max_root_dir_entries;
    uint16_t total_sectors;
    uint8_t media_descriptor;
    uint16_t sectors_per_fat;
    uint16_t sectors_per_track;
    uint16_t number_of_heads;
    uint32_t hidden_sectors;
    uint32_t large_sectors;
    uint8_t drive_number;
    uint8_t reserved;
    uint8_t boot_signature[8];
} FAT16_BootSector;

// Function to read a sector from a disk image
int read_sector(void *buffer, FILE *disk_image, uint32_t sector_number) {
    // Seek to the start of the sector
    if (fseek(disk_image, sector_number * SECTOR_SIZE, SEEK_SET) != 0) {
        return -1;
    }

    // Read the sector
    if (fread(buffer, SECTOR_SIZE, 1, disk_image) != 1) {
        return -1;
    }

    return 0;
}

// Function to get the file allocation table (FAT) entry for a given cluster
uint16_t get_fat_entry(FILE *disk_image, uint32_t cluster_number) {
    // Calculate the sector and offset of the FAT entry
    uint32_t sector_number = cluster_number / (SECTOR_SIZE * 8);
    uint32_t offset = (cluster_number % (SECTOR_SIZE * 8)) * 2;

    // Read the sector containing the FAT entry
    uint16_t fat_entry;
    if (read_sector(&fat_entry, disk_image, sector_number) != 0) {
        return 0xffff;
    }

    // Extract the FAT entry
    return fat_entry >> offset;
}

// Function to follow a chain of FAT entries and return the cluster number of the last cluster in the chain
uint32_t follow_fat_chain(FILE *disk_image, uint32_t first_cluster_number) {
    uint32_t cluster_number = first_cluster_number;

    while (cluster_number != 0xffff) {
        cluster_number = get_fat_entry(disk_image, cluster_number);
    }

    return cluster_number;
}

// Function to recover a file from a FAT16 disk image
int recover_file(FILE *disk_image, char *filename, uint32_t first_cluster_number) {
    // Open a file for writing
    FILE *output_file = fopen(filename, "wb");
    if (output_file == NULL) {
        return -1;
    }

    // Follow the FAT chain and read the file data
    uint32_t cluster_number = first_cluster_number;
    while (cluster_number != 0xffff) {
        // Calculate the sector number of the cluster
        uint32_t sector_number = (cluster_number - 2) * (SECTOR_SIZE / sizeof(uint16_t));

        // Read the sector
        uint16_t data[SECTOR_SIZE / sizeof(uint16_t)];
        if (read_sector(data, disk_image, sector_number) != 0) {
            fclose(output_file);
            return -1;
        }

        // Write the data to the output file
        fwrite(data, SECTOR_SIZE, 1, output_file);

        // Get the next cluster number in the chain
        cluster_number = get_fat_entry(disk_image, cluster_number);
    }

    // Close the output file
    fclose(output_file);

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <disk image> <output directory>\n", argv[0]);
        return -1;
    }

    // Open the disk image file
    FILE *disk_image = fopen(argv[1], "rb");
    if (disk_image == NULL) {
        printf("Error opening disk image file\n");
        return -1;
    }

    // Read the boot sector
    FAT16_BootSector boot_sector;
    if (read_sector(&boot_sector, disk_image, 0) != 0) {
        fclose(disk_image);
        printf("Error reading boot sector\n");
        return -1;
    }

    // Calculate the number of sectors in the root directory
    uint32_t root_directory_sectors = (boot_sector.max_root_dir_entries * 32) / SECTOR_SIZE;

    // Create the output directory
    if (mkdir(argv[2], 0755) != 0) {
        fclose(disk_image);
        printf("Error creating output directory\n");
        return -1;
    }

    // Parse the root directory and recover files
    for (uint32_t sector_number = 1; sector_number <= root_directory_sectors; sector_number++) {
        // Read the sector
        uint8_t sector_data[SECTOR_SIZE];
        if (read_sector(sector_data, disk_image, sector_number) != 0) {
            fclose(disk_image);
            printf("Error reading sector %u\n", sector_number);
            return -1;
        }

        // Parse the directory entries in the sector
        for (uint32_t offset = 0; offset < SECTOR_SIZE; offset += 32) {
            // Check if the directory entry is empty
            if (sector_data[offset] == 0xe5) {
                continue;
            }

            // Check if the directory entry is a file
            if ((sector_data[offset + 11] & 0x10) == 0) {
                continue;
            }

            // Extract the filename and extension
            char filename[13];
            strncpy(filename, (char *)&sector_data[offset], 8);
            filename[8] = '.';
            strncpy(filename + 9, (char *)&sector_data[offset + 8], 3);
            filename[12] = '\0';

            // Extract the first cluster number
            uint32_t first_cluster_number = (sector_data[offset + 20] << 8) | sector_data[offset + 21];

            // Recover the file
            if (recover_file(disk_image, filename, first_cluster_number) != 0) {
                fclose(disk_image);
                printf("Error recovering file %s\n", filename);
                return -1;
            }
        }
    }

    // Close the disk image file
    fclose(disk_image);

    return 0;
}