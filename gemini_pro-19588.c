//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store file information
typedef struct file_info {
    char name[256];
    long size;
    unsigned char *data;
} file_info;

// Function to recover files from a disk image
int recover_files(char *disk_image) {
    // Open the disk image file
    FILE *disk_file = fopen(disk_image, "rb");
    if (disk_file == NULL) {
        perror("Error opening disk image file");
        return -1;
    }

    // Read the file allocation table
    unsigned char fat[512];
    fseek(disk_file, 0x200, SEEK_SET);
    fread(fat, 512, 1, disk_file);

    // Read the root directory
    unsigned char root_dir[512];
    fseek(disk_file, 0x3e0, SEEK_SET);
    fread(root_dir, 512, 1, disk_file);

    // Iterate through the root directory and recover files
    int i, j, k;
    for (i = 0; i < 512; i += 32) {
        // Check if the file is deleted
        if (root_dir[i] == 0xe5) {
            continue;
        }

        // Get the file name
        char name[12];
        for (j = 0; j < 11; j++) {
            name[j] = root_dir[i + j];
        }
        name[11] = '\0';

        // Get the file size
        unsigned long size = root_dir[i + 28] | (root_dir[i + 29] << 8) | (root_dir[i + 30] << 16) | (root_dir[i + 31] << 24);

        // Get the file data
        unsigned char *data = malloc(size);
        unsigned long cluster = root_dir[i + 26] | (root_dir[i + 27] << 8);
        while (cluster != 0xffff) {
            fseek(disk_file, 0x200 + (cluster - 2) * 512, SEEK_SET);
            fread(data + k, 512, 1, disk_file);
            k += 512;
            cluster = fat[cluster];
        }

        // Save the file to disk
        FILE *output_file = fopen(name, "wb");
        if (output_file == NULL) {
            perror("Error opening output file");
            free(data);
            return -1;
        }
        fwrite(data, size, 1, output_file);
        fclose(output_file);
        free(data);
    }

    // Close the disk image file
    fclose(disk_file);

    return 0;
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <disk_image>\n", argv[0]);
        return -1;
    }

    // Recover files from the disk image
    int result = recover_files(argv[1]);
    if (result != 0) {
        return result;
    }

    return 0;
}