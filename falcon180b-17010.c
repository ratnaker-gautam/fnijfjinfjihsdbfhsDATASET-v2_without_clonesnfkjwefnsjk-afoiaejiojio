//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage:./program <file_name> <output_file_name>\n");
        return 1;
    }

    // Open input file
    int input_fd = open(argv[1], O_RDONLY);
    if (input_fd == -1) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Create output file
    int output_fd = open(argv[2], O_WRONLY|O_CREAT|O_TRUNC, 0666);
    if (output_fd == -1) {
        printf("Error creating output file.\n");
        close(input_fd);
        return 1;
    }

    // Get file size
    struct stat file_stat;
    if (fstat(input_fd, &file_stat) == -1) {
        printf("Error getting file size.\n");
        close(input_fd);
        close(output_fd);
        return 1;
    }

    // Allocate buffer
    char *buffer = malloc(BUFFER_SIZE);
    if (buffer == NULL) {
        printf("Error allocating buffer.\n");
        close(input_fd);
        close(output_fd);
        return 1;
    }

    // Read input file
    int bytes_read;
    int total_bytes_read = 0;
    while ((bytes_read = read(input_fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(output_fd, buffer, bytes_read)!= bytes_read) {
            printf("Error writing to output file.\n");
            free(buffer);
            close(input_fd);
            close(output_fd);
            return 1;
        }
        total_bytes_read += bytes_read;
        if (total_bytes_read == file_stat.st_size) {
            break;
        }
    }

    // Close files and free buffer
    if (bytes_read == -1) {
        printf("Error reading from input file.\n");
        free(buffer);
        close(input_fd);
        close(output_fd);
        return 1;
    }
    if (close(input_fd) == -1) {
        printf("Error closing input file.\n");
        free(buffer);
        close(output_fd);
        return 1;
    }
    if (close(output_fd) == -1) {
        printf("Error closing output file.\n");
        free(buffer);
        return 1;
    }
    free(buffer);

    printf("Data recovery successful!\n");
    return 0;
}