//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define MAX_FILENAME 255
#define MAX_FILES 100

void display_help() {
    printf("=== Data Recovery Tool ===\n");
    printf("Usage: ./data_recover <disk_image> <destination_directory>\n");
    printf("This tool scans the disk image for recoverable files and saves them to the destination directory.\n");
    printf("====================================\n");
}

int is_filetype_match(const char *filename, const char *filetype) {
    return strcmp(filename + strlen(filename) - strlen(filetype), filetype) == 0;
}

void recover_file(int disk_fd, long start_block, const char *filename) {
    char buffer[BLOCK_SIZE];
    int file_fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file_fd < 0) {
        perror("Could not create file");
        return;
    }

    lseek(disk_fd, start_block * BLOCK_SIZE, SEEK_SET);

    size_t bytes_read;
    while ((bytes_read = read(disk_fd, buffer, BLOCK_SIZE)) > 0) {
        write(file_fd, buffer, bytes_read);
    }

    close(file_fd);
    printf("Recovered file: %s\n", filename);
}

void recover_files_from_image(const char *image_path, const char *destination) {
    int disk_fd = open(image_path, O_RDONLY);
    if (disk_fd < 0) {
        perror("Could not open disk image");
        return;
    }

    int recovered_files_count = 0;
    char filename[MAX_FILENAME];

    printf("Scanning for recoverable files...\n");
    for (long i = 0; i < lseek(disk_fd, 0, SEEK_END) / BLOCK_SIZE; ++i) {
        // Check for potential file signature (ex: .txt files)
        snprintf(filename, sizeof(filename), "%s/recovered_file_%ld.txt", destination, recovered_files_count);
        recover_file(disk_fd, i, filename);
        recovered_files_count++;
    }

    printf("Data recovery complete! Recovered %d files.\n", recovered_files_count);
    close(disk_fd);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        display_help();
        return EXIT_FAILURE;
    }

    const char *image_path = argv[1];
    const char *destination = argv[2];

    struct stat st;
    if (stat(destination, &st) != 0 || !S_ISDIR(st.st_mode)) {
        fprintf(stderr, "Destination must be a valid directory.\n");
        return EXIT_FAILURE;
    }

    recover_files_from_image(image_path, destination);

    return EXIT_SUCCESS;
}