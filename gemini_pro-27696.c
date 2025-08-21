//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store file metadata
typedef struct {
    char filename[256];
    int size;
    int start_block;
} FileMetadata;

// Structure to store disk block
typedef struct {
    char data[512];
    int next_block;
} DiskBlock;

// Global variables
FileMetadata files[100];
DiskBlock disk[1000];
int num_files = 0;
int num_blocks = 0;

// Function to read disk image
void read_disk_image(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening disk image");
        exit(1);
    }

    // Read disk blocks
    while (!feof(fp)) {
        fread(&disk[num_blocks], sizeof(DiskBlock), 1, fp);
        num_blocks++;
    }

    fclose(fp);
}

// Function to parse file allocation table
void parse_fat() {
    int i, j;

    // Iterate over FAT entries
    for (i = 0; i < num_blocks; i++) {
        // Check if block is allocated
        if (disk[i].next_block != -1) {
            // Find file corresponding to block
            for (j = 0; j < num_files; j++) {
                if (files[j].start_block == i) {
                    // Update file metadata
                    files[j].size += 512;
                    break;
                }
            }
        }
    }
}

// Function to recover files
void recover_files() {
    int i, j;

    // Iterate over files
    for (i = 0; i < num_files; i++) {
        // Open output file
        FILE *fp = fopen(files[i].filename, "wb");
        if (!fp) {
            perror("Error opening output file");
            exit(1);
        }

        // Iterate over file blocks
        int block_num = files[i].start_block;
        while (block_num != -1) {
            // Write block data to output file
            fwrite(disk[block_num].data, 512, 1, fp);

            // Get next block number
            block_num = disk[block_num].next_block;
        }

        fclose(fp);
    }
}

// Main function
int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <disk image file>\n", argv[0]);
        exit(1);
    }

    // Read disk image
    read_disk_image(argv[1]);

    // Parse file allocation table
    parse_fat();

    // Recover files
    recover_files();

    return 0;
}