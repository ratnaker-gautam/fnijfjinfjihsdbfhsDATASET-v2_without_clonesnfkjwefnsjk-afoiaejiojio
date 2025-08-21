//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 4096
#define MAGIC_HEADER "RECOVERY"

void print_usage(const char *program_name) {
    printf("Usage: %s <path_to_device> <output_directory>\n", program_name);
}

void recover_data(const char *device_path, const char *output_dir) {
    int fd, out_fd;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read, bytes_written;
    char output_file[256];

    fd = open(device_path, O_RDONLY);
    if (fd == -1) {
        perror("Error opening device");
        exit(EXIT_FAILURE);
    }

    // Create output directory if it does not exist
    struct stat st = {0};
    if (stat(output_dir, &st) == -1) {
        mkdir(output_dir, 0755);
    }

    // Create a recovery file
    snprintf(output_file, sizeof(output_file), "%s/recovered_data.bin", output_dir);
    out_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out_fd == -1) {
        perror("Error creating output file");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("Starting data recovery from %s...\n", device_path);
    
    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        // Check for magic header in the read buffer
        if (memcmp(buffer, MAGIC_HEADER, strlen(MAGIC_HEADER)) == 0) {
            // If found, write to output file
            bytes_written = write(out_fd, buffer, bytes_read);
            if (bytes_written != bytes_read) {
                perror("Error writing to output file");
                close(fd);
                close(out_fd);
                exit(EXIT_FAILURE);
            }
        }
    }

    if (bytes_read == -1) {
        perror("Error reading from device");
    } else {
        printf("Data recovery completed successfully.\n");
    }

    close(fd);
    close(out_fd);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    recover_data(argv[1], argv[2]);

    return EXIT_SUCCESS;
}