//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define MAX_FILES 1024
#define MAGIC_NUMBER 0xCAFEBABE

typedef struct {
    char name[64];
    size_t size;
    unsigned int magic_number;
} FileEntry;

void print_file_info(FileEntry *file) {
    if (file->magic_number == MAGIC_NUMBER) {
        printf("Recovered File: %s | Size: %zu bytes\n", file->name, file->size);
    }
}

int scan_for_files(FILE *disk_image) {
    unsigned char buffer[BLOCK_SIZE];
    size_t total_files = 0;
    
    while (fread(buffer, 1, BLOCK_SIZE, disk_image) == BLOCK_SIZE) {
        FileEntry *file = (FileEntry *)buffer;
        
        // Check for magic number in the block
        if (file->magic_number == MAGIC_NUMBER) {
            print_file_info(file);
            total_files++;
        }
    }
    
    return total_files;
}

FILE *open_disk_image(const char *filename) {
    FILE *disk_image = fopen(filename, "rb");
    if (!disk_image) {
        perror("Failed to open disk image");
        return NULL;
    }
    return disk_image;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk_image>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *disk_image = open_disk_image(argv[1]);
    if (!disk_image) {
        return EXIT_FAILURE;
    }

    printf("Scanning for recoverable files...\n");
    int total_files = scan_for_files(disk_image);
    
    if (total_files == 0) {
        printf("No recoverable files found.\n");
    }
    
    printf("Scan complete. Total files recovered: %d\n", total_files);
    
    fclose(disk_image);
    return EXIT_SUCCESS;
}