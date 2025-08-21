//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1000000

struct file {
    char name[256];
    unsigned char data[MAX_FILE_SIZE];
    unsigned int size;
};

struct file files[MAX_FILES];
unsigned int num_files = 0;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <disk image>\n", argv[0]);
        return 1;
    }

    FILE *disk = fopen(argv[1], "rb");
    if (disk == NULL) {
        printf("Error opening disk image\n");
        return 1;
    }

    // Read the boot sector
    unsigned char boot_sector[512];
    fread(boot_sector, 1, 512, disk);

    // Get the number of sectors per cluster
    unsigned int sectors_per_cluster = boot_sector[11];

    // Get the number of sectors in the data area
    unsigned int num_sectors = boot_sector[19] * boot_sector[20];

    // Get the start of the data area
    unsigned int data_start = boot_sector[24] * boot_sector[25];

    // Read the FAT
    unsigned char fat[num_sectors];
    fseek(disk, data_start + sectors_per_cluster * 2, SEEK_SET);
    fread(fat, 1, num_sectors, disk);

    // Read the files
    unsigned int cluster = 2;
    while (cluster < num_sectors) {
        // Read the file header
        unsigned char file_header[32];
        fseek(disk, data_start + cluster * sectors_per_cluster, SEEK_SET);
        fread(file_header, 1, 32, disk);

        // Get the file name
        char file_name[256];
        strncpy(file_name, file_header, 11);
        file_name[11] = '\0';

        // Get the file size
        unsigned int file_size = file_header[28] * 256 + file_header[29];

        // Read the file data
        unsigned char file_data[MAX_FILE_SIZE];
        fseek(disk, data_start + cluster * sectors_per_cluster + 32, SEEK_SET);
        fread(file_data, 1, file_size, disk);

        // Add the file to the list of files
        strcpy(files[num_files].name, file_name);
        memcpy(files[num_files].data, file_data, file_size);
        files[num_files].size = file_size;
        num_files++;

        // Get the next cluster
        cluster = fat[cluster];
    }

    // Print the list of files
    for (unsigned int i = 0; i < num_files; i++) {
        printf("%s (%u bytes)\n", files[i].name, files[i].size);
    }

    // Close the disk image
    fclose(disk);

    return 0;
}