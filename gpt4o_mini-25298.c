//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>

#define BLOCK_SIZE 512
#define MAX_FILES_TO_RECOVER 10
#define SEARCH_AREA (BLOCK_SIZE * 1024) // 512 KB for recoverable data search
#define MAGIC_HEADER "MAGIC"

typedef struct {
    uint32_t file_id;
    char filename[50];
    uint32_t file_size;
} FileHeader;

void display_error(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void recover_file(int src_fd, FileHeader *file, off_t position) {
    char buffer[BLOCK_SIZE];
    int bytes_read;

    // Open file for writing 
    FILE *out = fopen(file->filename, "wb");
    if (out == NULL) display_error("Failed to create output file");

    // Read the file data into buffer and write it to the output file
    lseek(src_fd, position, SEEK_SET);
    while (file->file_size > 0) {
        bytes_read = read(src_fd, buffer, BLOCK_SIZE);
        if(bytes_read < 0) display_error("Failed to read from input file");

        fwrite(buffer, 1, bytes_read, out);
        file->file_size -= bytes_read;
    }

    fclose(out);
    printf("Recovered file: %s with ID: %u\n", file->filename, file->file_id);
}

void search_recoverable_files(int src_fd) {
    char block[SEARCH_AREA];
    int bytes_read = read(src_fd, block, SEARCH_AREA);

    if (bytes_read < 0) display_error("Error reading from source file");

    int files_recovered = 0;
    for (size_t i = 0; i < bytes_read; i++) {
        // Check for potential magic header indicating the start of a lost file
        if (memcmp(&block[i], MAGIC_HEADER, strlen(MAGIC_HEADER)) == 0) {
            // Extract the header for the file
            FileHeader *file = (FileHeader *)&block[i];
            if (file->file_id && files_recovered < MAX_FILES_TO_RECOVER) {
                recover_file(src_fd, file, i + sizeof(FileHeader));
                i += sizeof(FileHeader) + file->file_size; // Move index past this file
                files_recovered++;
            }
        }
    }
    
    if (files_recovered == 0) {
        printf("No recoverable files found.\n");
    }
}

void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s <source_file>\n", prog_name);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
    }

    // Open the source file
    int src_fd = open(argv[1], O_RDONLY);
    if (src_fd < 0) display_error("Failed to open source file");

    search_recoverable_files(src_fd);

    close(src_fd);
    return 0;
}