//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECTOR_SIZE 512
#define BUFFER_SIZE 1024

typedef struct {
    char *buffer;
    unsigned int size;
} Buffer;

typedef struct {
    FILE *file;
    unsigned int start_sector;
    unsigned int end_sector;
} FileInfo;

int read_sector(FileInfo *file, unsigned int sector_number, Buffer *buffer) {
    if (fseek(file->file, sector_number * SECTOR_SIZE, SEEK_SET) != 0) {
        return -1;
    }
    if (fread(buffer->buffer, SECTOR_SIZE, 1, file->file) != 1) {
        return -1;
    }
    buffer->size = SECTOR_SIZE;
    return 0;
}

int write_sector(FileInfo *file, unsigned int sector_number, Buffer *buffer) {
    if (fseek(file->file, sector_number * SECTOR_SIZE, SEEK_SET) != 0) {
        return -1;
    }
    if (fwrite(buffer->buffer, SECTOR_SIZE, 1, file->file) != 1) {
        return -1;
    }
    return 0;
}

int find_first_fat_sector(FILE *file) {
    unsigned char buffer[SECTOR_SIZE];
    if (fseek(file, 0, SEEK_SET) != 0) {
        return -1;
    }
    if (fread(buffer, SECTOR_SIZE, 1, file) != 1) {
        return -1;
    }
    // Check if the boot sector is valid
    if (buffer[0] != 0xEB || buffer[1] != 0x3C || buffer[2] != 0x90) {
        return -1;
    }
    // Get the number of sectors per FAT
    unsigned int sectors_per_fat = buffer[20] | (buffer[21] << 8);
    // Return the first sector of the FAT
    return buffer[17] | (buffer[18] << 8) | (buffer[19] << 16) | (buffer[20] << 24);
}

int find_file(FILE *file, char *filename) {
    // Find the first FAT sector
    int first_fat_sector = find_first_fat_sector(file);
    if (first_fat_sector == -1) {
        return -1;
    }
    
    // Read the FAT sectors into memory
    Buffer buffer;
    buffer.buffer = malloc(BUFFER_SIZE);
    if (buffer.buffer == NULL) {
        return -1;
    }
    buffer.size = 0;
    for (unsigned int i = first_fat_sector; i < first_fat_sector + 8; i++) {
        if (read_sector(file, i, &buffer) != 0) {
            free(buffer.buffer);
            return -1;
        }
    }
   
    // Search the FAT for the file's first cluster
    unsigned int cluster_number = 0;
    for (unsigned int i = 0; i < BUFFER_SIZE; i++) {
        if (buffer.buffer[i] == 0xE5) {
            // This cluster is available
            continue;
        }
        if (buffer.buffer[i] == 0xFF) {
            // This is the last cluster in the file
            break;
        }
        cluster_number = buffer.buffer[i];
        break;
    }

    // Follow the cluster chain until we find the end of the file
    unsigned int sector_number = 0;
    while (cluster_number != 0xFF) {
        // Calculate the sector number of the first sector in this cluster
        sector_number = cluster_number * 8 + first_fat_sector + 8;

        // Read the sector into memory
        if (read_sector(file, sector_number, &buffer) != 0) {
            free(buffer.buffer);
            return -1;
        }

        // Search the sector for the file's data
        for (unsigned int i = 0; i < SECTOR_SIZE; i++) {
            if (buffer.buffer[i] == 0x00) {
                // This is the end of the file
                break;
            }
            // Check if this character matches the file's name
            if (buffer.buffer[i] != filename[i]) {
                // This is not the file we're looking for
                break;
            }
        }

        // If we found the end of the file, break out of the loop
        if (buffer.buffer[0] == 0x00) {
            break;
        }

        // Get the next cluster number from the FAT
        cluster_number = buffer.buffer[SECTOR_SIZE - 1];
    }

    // Free the memory used by the buffer
    free(buffer.buffer);

    // Return the sector number of the first sector of the file
    return sector_number;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <filename> <output file>\n", argv[0]);
        return 1;
    }

    // Open the disk image file
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: Could not open disk image file.\n");
        return 1;
    }

    // Find the file's first sector
    int first_sector = find_file(file, argv[2]);
    if (first_sector == -1) {
        printf("Error: Could not find file.\n");
        fclose(file);
        return 1;
    }

    // Open the output file
    FILE *output_file = fopen(argv[3], "wb");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(file);
        return 1;
    }

    // Read the file's sectors into the output file
    Buffer buffer;
    buffer.buffer = malloc(BUFFER_SIZE);
    if (buffer.buffer == NULL) {
        printf("Error: Out of memory.\n");
        fclose(file);
        fclose(output_file);
        return 1;
    }
    buffer.size = 0;
    for (unsigned int i = first_sector; i < first_sector + 8; i++) {
        if (read_sector(file, i, &buffer) != 0) {
            printf("Error: Could not read sector.\n");
            free(buffer.buffer);
            fclose(file);
            fclose(output_file);
            return 1;
        }
        if (fwrite(buffer.buffer, SECTOR_SIZE, 1, output_file) != 1) {
            printf("Error: Could not write to output file.\n");
            free(buffer.buffer);
            fclose(file);
            fclose(output_file);
            return 1;
        }
    }

    // Free the memory used by the buffer
    free(buffer.buffer);

    // Close the files
    fclose(file);
    fclose(output_file);

    return 0;
}