//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    int input_fd = open(argv[1], O_RDONLY);
    if (input_fd == -1) {
        printf("Error opening input file.\n");
        return 1;
    }

    int output_fd = open(argv[2], O_CREAT | O_WRONLY, 0644);
    if (output_fd == -1) {
        printf("Error creating output file.\n");
        close(input_fd);
        return 1;
    }

    struct stat input_stat;
    if (fstat(input_fd, &input_stat) == -1) {
        printf("Error getting input file size.\n");
        close(input_fd);
        close(output_fd);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    ssize_t total_bytes_read = 0;
    while ((bytes_read = read(input_fd, buffer, BUFFER_SIZE)) > 0) {
        if (total_bytes_read >= input_stat.st_size) {
            break;
        }

        ssize_t bytes_written = write(output_fd, buffer, bytes_read);
        if (bytes_written!= bytes_read) {
            printf("Error writing to output file.\n");
            close(input_fd);
            close(output_fd);
            return 1;
        }

        total_bytes_read += bytes_read;
    }

    close(input_fd);
    close(output_fd);

    printf("Data recovery successful.\n");
    return 0;
}