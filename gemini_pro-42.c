//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _file_info {
    char *name;
    long size;
    long offset;
} file_info;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk image>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *disk = fopen(argv[1], "rb");
    if (disk == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Read the boot sector
    unsigned char boot_sector[512];
    if (fread(boot_sector, sizeof(boot_sector), 1, disk) != 1) {
        perror("fread");
        return EXIT_FAILURE;
    }

    // Check if the boot sector is valid
    if (boot_sector[510] != 0x55 || boot_sector[511] != 0xaa) {
        fprintf(stderr, "Invalid boot sector\n");
        return EXIT_FAILURE;
    }

    // Read the partition table
    unsigned char partition_table[64];
    if (fseek(disk, 512, SEEK_SET) != 0) {
        perror("fseek");
        return EXIT_FAILURE;
    }
    if (fread(partition_table, sizeof(partition_table), 1, disk) != 1) {
        perror("fread");
        return EXIT_FAILURE;
    }

    // Find the first non-empty partition
    int partition_index = -1;
    for (int i = 0; i < 4; i++) {
        if (partition_table[16 * i + 4] != 0) {
            partition_index = i;
            break;
        }
    }

    if (partition_index == -1) {
        fprintf(stderr, "No non-empty partitions found\n");
        return EXIT_FAILURE;
    }

    // Read the partition entry
    unsigned char partition_entry[16];
    memcpy(partition_entry, &partition_table[16 * partition_index], 16);

    // Calculate the partition offset and size
    long partition_offset = partition_entry[8] | (partition_entry[9] << 8) | (partition_entry[10] << 16) | (partition_entry[11] << 24);
    long partition_size = partition_entry[12] | (partition_entry[13] << 8) | (partition_entry[14] << 16) | (partition_entry[15] << 24);

    // Seek to the start of the partition
    if (fseek(disk, partition_offset, SEEK_SET) != 0) {
        perror("fseek");
        return EXIT_FAILURE;
    }

    // Read the FAT table
    unsigned char fat_table[partition_size / 512];
    if (fread(fat_table, sizeof(fat_table), 1, disk) != 1) {
        perror("fread");
        return EXIT_FAILURE;
    }

    // Find the first free cluster
    int free_cluster = -1;
    for (int i = 2; i < partition_size / 512; i++) {
        if (fat_table[i] == 0) {
            free_cluster = i;
            break;
        }
    }

    if (free_cluster == -1) {
        fprintf(stderr, "No free clusters found\n");
        return EXIT_FAILURE;
    }

    // Find the first non-zero entry in the root directory
    int root_directory_index = -1;
    for (int i = 0; i < 512; i++) {
        unsigned char entry[32];
        if (fread(entry, sizeof(entry), 1, disk) != 1) {
            perror("fread");
            return EXIT_FAILURE;
        }
        if (entry[0] != 0) {
            root_directory_index = i;
            break;
        }
    }

    if (root_directory_index == -1) {
        fprintf(stderr, "No non-zero entries found in the root directory\n");
        return EXIT_FAILURE;
    }

    // Read the root directory entry
    unsigned char root_directory_entry[32];
    memcpy(root_directory_entry, &disk[32 * root_directory_index], 32);

    // Calculate the file offset and size
    long file_offset = (root_directory_entry[26] | (root_directory_entry[27] << 8)) * 512;
    long file_size = root_directory_entry[28] | (root_directory_entry[29] << 8) | (root_directory_entry[30] << 16) | (root_directory_entry[31] << 24);

    // Seek to the start of the file
    if (fseek(disk, file_offset, SEEK_SET) != 0) {
        perror("fseek");
        return EXIT_FAILURE;
    }

    // Read the file data
    unsigned char file_data[file_size];
    if (fread(file_data, sizeof(file_data), 1, disk) != 1) {
        perror("fread");
        return EXIT_FAILURE;
    }

    // Write the file to a new file
    FILE *new_file = fopen("recovered_file", "wb");
    if (new_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    if (fwrite(file_data, sizeof(file_data), 1, new_file) != 1) {
        perror("fwrite");
        return EXIT_FAILURE;
    }
    fclose(new_file);

    fclose(disk);
    return EXIT_SUCCESS;
}