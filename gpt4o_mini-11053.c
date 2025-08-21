//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define FILE_CHUNK_SIZE 1024 * BLOCK_SIZE

void log_error(const char *message) {
    perror(message);
}

void recover_file(const char *device, const char *output_file) {
    int fd = open(device, O_RDONLY);
    if (fd == -1) {
        log_error("Failed to open device file");
        return;
    }

    int out_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out_fd == -1) {
        log_error("Failed to open output file");
        close(fd);
        return;
    }

    void *buffer = malloc(FILE_CHUNK_SIZE);
    if (!buffer) {
        log_error("Failed to allocate memory");
        close(fd);
        close(out_fd);
        return;
    }

    ssize_t bytes_read;
    ssize_t total_bytes_written = 0;
    
    while ((bytes_read = read(fd, buffer, FILE_CHUNK_SIZE)) > 0) {
        ssize_t bytes_written = write(out_fd, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            log_error("Failed to write data to output file");
            break;
        }
        total_bytes_written += bytes_written;
    }

    if (bytes_read == -1) {
        log_error("Error reading from device file");
    } else {
        printf("Recovery successful: %zd bytes recovered to %s\n", total_bytes_written, output_file);
    }

    free(buffer);
    close(fd);
    close(out_fd);
}

void display_help() {
    printf("Simple C Data Recovery Tool\n");
    printf("Usage: recover <device> <output_file>\n");
    printf("Example: recover /dev/sdX recovered_data.img\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        display_help();
        return EXIT_FAILURE;
    }

    const char *device = argv[1];
    const char *output_file = argv[2];

    recover_file(device, output_file);

    return EXIT_SUCCESS;
}