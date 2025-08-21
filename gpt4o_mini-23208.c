//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BLOCK_SIZE 512
#define MAX_FILES 256

typedef struct {
    char filename[256];
    off_t start_block;
    size_t size;
} FileEntry;

typedef struct {
    FileEntry entries[MAX_FILES];
    int count;
} FileCatalog;

// Function prototype declarations
void recover_files(const char *disk_image, const char *output_dir);
void extract_file(int disk_fd, const FileEntry *file_entry, const char *output_dir);
void read_catalog(int disk_fd, FileCatalog *catalog);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <disk_image> <output_directory>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *disk_image = argv[1];
    const char *output_dir = argv[2];

    recover_files(disk_image, output_dir);

    return EXIT_SUCCESS;
}

void recover_files(const char *disk_image, const char *output_dir) {
    int disk_fd = open(disk_image, O_RDONLY);
    if (disk_fd < 0) {
        perror("Failed to open disk image");
        exit(EXIT_FAILURE);
    }

    FileCatalog catalog;
    memset(&catalog, 0, sizeof(catalog));

    read_catalog(disk_fd, &catalog);

    for (int i = 0; i < catalog.count; i++) {
        extract_file(disk_fd, &catalog.entries[i], output_dir);
    }

    close(disk_fd);
}

void read_catalog(int disk_fd, FileCatalog *catalog) {
    off_t catalog_offset = 0; // Assume the catalog starts at block 0
    ssize_t bytes_read;
    
    lseek(disk_fd, catalog_offset, SEEK_SET);
    bytes_read = read(disk_fd, catalog, sizeof(FileCatalog));
    
    if (bytes_read < 0) {
        perror("Failed to read catalog from disk image");
        exit(EXIT_FAILURE);
    }

    if (bytes_read == 0) {
        fprintf(stderr, "No files found in catalog.\n");
    } else {
        catalog->count = bytes_read / sizeof(FileEntry);
    }
}

void extract_file(int disk_fd, const FileEntry *file_entry, const char *output_dir) {
    char output_path[512];
    snprintf(output_path, sizeof(output_path), "%s/%s", output_dir, file_entry->filename);
    
    int output_fd = open(output_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (output_fd < 0) {
        perror("Failed to create output file");
        return;
    }

    off_t position = file_entry->start_block * BLOCK_SIZE;
    lseek(disk_fd, position, SEEK_SET);
    
    char buffer[BLOCK_SIZE];
    size_t bytes_left = file_entry->size;
    
    while (bytes_left > 0) {
        size_t to_read = bytes_left < BLOCK_SIZE ? bytes_left : BLOCK_SIZE;
        ssize_t bytes_read = read(disk_fd, buffer, to_read);
        
        if (bytes_read < 0) {
            perror("Error reading from disk image");
            close(output_fd);
            return;
        }
        
        write(output_fd, buffer, bytes_read);
        bytes_left -= bytes_read;
    }
    close(output_fd);
    printf("Recovered file: %s\n", output_path);
}