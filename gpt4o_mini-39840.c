//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100
#define FILE_NAME_LENGTH 256

typedef struct {
    char filename[FILE_NAME_LENGTH];
    off_t offset;
    size_t size;
} FileInfo;

void print_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void search_for_files(int disk_fd, FileInfo *files, int *file_count) {
    char buffer[BLOCK_SIZE];
    off_t current_offset = 0;

    while (read(disk_fd, buffer, BLOCK_SIZE) > 0) {
        // Simple heuristic for finding files
        if (buffer[0] != '\0') {
            FileInfo file;

            snprintf(file.filename, FILE_NAME_LENGTH, "recovered_file_%lld.bin", (long long)current_offset);
            file.offset = current_offset;
            file.size = BLOCK_SIZE;

            files[(*file_count)++] = file;
        }
        current_offset += BLOCK_SIZE;
    }
}

void recover_file(int disk_fd, FileInfo *file_info) {
    char buffer[BLOCK_SIZE];
    ssize_t bytes_read;

    lseek(disk_fd, file_info->offset, SEEK_SET);
    bytes_read = read(disk_fd, buffer, file_info->size);
    if (bytes_read < 0) {
        print_error("Error reading disk");
    }

    FILE *out_file = fopen(file_info->filename, "wb");
    if (!out_file) {
        print_error("Error creating output file");
    }

    fwrite(buffer, 1, bytes_read, out_file);
    fclose(out_file);
}

void recover_files(int disk_fd, FileInfo *files, int file_count) {
    for (int i = 0; i < file_count; i++) {
        recover_file(disk_fd, &files[i]);
        printf("Recovered: %s\n", files[i].filename);
    }
}

void cleanup(FileInfo *files) {
    free(files);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk_image>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int disk_fd = open(argv[1], O_RDONLY);
    if (disk_fd < 0) {
        print_error("Failed to open disk image");
    }

    FileInfo *files = (FileInfo *)malloc(MAX_FILES * sizeof(FileInfo));
    if (!files) {
        print_error("Memory allocation failed");
    }
    int file_count = 0;

    search_for_files(disk_fd, files, &file_count);
    printf("Found %d files to recover.\n", file_count);

    recover_files(disk_fd, files, file_count);
    
    cleanup(files);
    close(disk_fd);
    
    return 0;
}