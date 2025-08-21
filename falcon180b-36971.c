//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <file_path> <output_path>\n", argv[0]);
        return 1;
    }

    char *file_path = argv[1];
    char *output_path = argv[2];

    int fd_in = open(file_path, O_RDONLY);
    if (fd_in == -1) {
        printf("Error: Failed to open input file.\n");
        return 1;
    }

    struct stat file_stat;
    if (fstat(fd_in, &file_stat) == -1) {
        printf("Error: Failed to get file status.\n");
        close(fd_in);
        return 1;
    }

    char *buffer = malloc(BUFFER_SIZE);
    if (buffer == NULL) {
        printf("Error: Failed to allocate memory.\n");
        close(fd_in);
        return 1;
    }

    int fd_out = open(output_path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd_out == -1) {
        printf("Error: Failed to open output file.\n");
        free(buffer);
        close(fd_in);
        return 1;
    }

    int bytes_read = 0;
    while ((bytes_read = read(fd_in, buffer, BUFFER_SIZE)) > 0) {
        if (write(fd_out, buffer, bytes_read)!= bytes_read) {
            printf("Error: Failed to write to output file.\n");
            free(buffer);
            close(fd_in);
            close(fd_out);
            unlink(output_path);
            return 1;
        }
    }

    if (bytes_read == -1) {
        printf("Error: Failed to read from input file.\n");
        free(buffer);
        close(fd_in);
        close(fd_out);
        unlink(output_path);
        return 1;
    }

    close(fd_in);
    close(fd_out);

    printf("Data recovery successful! Output file created at %s.\n", output_path);

    free(buffer);
    return 0;
}