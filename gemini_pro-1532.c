//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define BYTES_PER_SECTOR 512
#define SECTORS_PER_CLUSTER 8
#define BYTES_PER_CLUSTER (BYTES_PER_SECTOR * SECTORS_PER_CLUSTER)
#define CLUSTERS_PER_FAT32_TABLE 4085
#define FAT_SIZE (CLUSTERS_PER_FAT32_TABLE * 4)
#define NUMBER_OF_FATS 2
#define BYTES_PER_BS 512
#define OFFSET_TO_FIRST_BOOT_SECTOR 63
#define OFFSET_TO_FIRST_PARTITION_TABLE 0x1BE
#define OFFSET_TO_PARTITION_TABLE_NUMBER_OF_ENTRIES 4
#define PARTITION_TABLE_ENTRY_SIZE 16

typedef struct {
    uint8_t status;
    uint8_t start_head;
    uint8_t start_cylinder_sector_high;
    uint8_t start_cylinder_sector_low;
    uint8_t partition_type;
    uint8_t end_head;
    uint8_t end_cylinder_sector_high;
    uint8_t end_cylinder_sector_low;
    uint32_t starting_cluster;
    uint32_t number_of_sectors;
} partition_table_entry;

typedef struct {
    uint8_t jump[3];
    char oem_id[8];
    uint16_t bytes_per_sector;
    uint8_t sectors_per_cluster;
    uint16_t reserved_sectors;
    uint8_t number_of_fats;
    uint16_t maximum_root_directory_entries;
    uint16_t total_sectors_small;
    uint8_t media_descriptor_type;
    uint16_t sectors_per_fat;
    uint16_t sectors_per_track;
    uint16_t number_of_heads;
    uint32_t hidden_sectors;
    uint32_t total_sectors_large;
} bios_parameter_block;

typedef struct {
    uint32_t dword;
} fat_entry;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <device path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *disk = fopen(argv[1], "rb+");
    if (disk == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fseek(disk, OFFSET_TO_FIRST_PARTITION_TABLE, SEEK_SET);
    partition_table_entry partition_table[4];
    fread(partition_table, PARTITION_TABLE_ENTRY_SIZE, 4, disk);

    uint32_t partition_offset = partition_table[0].starting_cluster * BYTES_PER_CLUSTER;
    fseek(disk, partition_offset, SEEK_SET);

    bios_parameter_block bpb;
    fread(&bpb, sizeof(bios_parameter_block), 1, disk);

    uint32_t fat_offset = bpb.reserved_sectors * BYTES_PER_SECTOR;
    fseek(disk, fat_offset, SEEK_SET);

    fat_entry fat[CLUSTERS_PER_FAT32_TABLE];
    fread(fat, sizeof(fat_entry), CLUSTERS_PER_FAT32_TABLE, disk);

    uint32_t root_directory_offset = fat_offset + (bpb.number_of_fats * FAT_SIZE);
    fseek(disk, root_directory_offset, SEEK_SET);

    // Read the root directory
    uint8_t root_directory[bpb.maximum_root_directory_entries * 32];
    fread(root_directory, sizeof(uint8_t), bpb.maximum_root_directory_entries * 32, disk);

    // Find the first empty root directory entry
    uint8_t *empty_root_directory_entry = root_directory;
    while (empty_root_directory_entry < root_directory + sizeof(root_directory) && empty_root_directory_entry[0] != 0) {
        empty_root_directory_entry += 32;
    }

    // Create a new file entry in the root directory
    empty_root_directory_entry[0] = 'F';
    empty_root_directory_entry[1] = 'I';
    empty_root_directory_entry[2] = 'L';
    empty_root_directory_entry[3] = 'E';
    empty_root_directory_entry[4] = 0x20;
    empty_root_directory_entry[5] = 0x00;
    empty_root_directory_entry[6] = 0x00;
    empty_root_directory_entry[7] = 0x00;
    empty_root_directory_entry[8] = 0x00;
    empty_root_directory_entry[9] = 0x00;
    empty_root_directory_entry[10] = 0x00;
    empty_root_directory_entry[11] = 0x00;
    empty_root_directory_entry[12] = 0x00;
    empty_root_directory_entry[13] = 0x00;
    empty_root_directory_entry[14] = 0x00;
    empty_root_directory_entry[15] = 0x00;
    empty_root_directory_entry[16] = 0x00;
    empty_root_directory_entry[17] = 0x00;
    empty_root_directory_entry[18] = 0x00;
    empty_root_directory_entry[19] = 0x00;
    empty_root_directory_entry[20] = 0x00;
    empty_root_directory_entry[21] = 0x00;
    empty_root_directory_entry[22] = 0x00;
    empty_root_directory_entry[23] = 0x00;
    empty_root_directory_entry[24] = 0x00;
    empty_root_directory_entry[25] = 0x00;
    empty_root_directory_entry[26] = 0x00;
    empty_root_directory_entry[27] = 0x00;
    empty_root_directory_entry[28] = 0x00;
    empty_root_directory_entry[29] = 0x00;
    empty_root_directory_entry[30] = 0x00;
    empty_root_directory_entry[31] = 0x00;

    // Write the new root directory entry to disk
    fseek(disk, root_directory_offset, SEEK_SET);
    fwrite(root_directory, sizeof(uint8_t), bpb.maximum_root_directory_entries * 32, disk);

    // Find a free cluster in the FAT
    uint32_t free_cluster = 0;
    for (uint32_t i = 0; i < CLUSTERS_PER_FAT32_TABLE; i++) {
        if (fat[i].dword == 0) {
            free_cluster = i;
            break;
        }
    }

    // Mark the cluster as used in the FAT
    fat[free_cluster].dword = 0xFFFFFFFF;
    fseek(disk, fat_offset, SEEK_SET);
    fwrite(fat, sizeof(fat_entry), CLUSTERS_PER_FAT32_TABLE, disk);

    // Write the data to the cluster
    fseek(disk, partition_offset + (free_cluster * BYTES_PER_CLUSTER), SEEK_SET);
    uint8_t data[] = "Hello, world!";
    fwrite(data, sizeof(data), 1, disk);

    fclose(disk);

    return EXIT_SUCCESS;
}