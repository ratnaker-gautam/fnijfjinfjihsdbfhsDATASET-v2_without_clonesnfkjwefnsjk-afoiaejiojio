//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <filename> <output>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    char *output = argv[2];

    int fd_in = open(filename, O_RDONLY);
    if (fd_in == -1) {
        fprintf(stderr, "Error: Could not open input file '%s'\n", filename);
        return 1;
    }

    struct stat st;
    if (fstat(fd_in, &st) == -1) {
        fprintf(stderr, "Error: Could not stat input file '%s'\n", filename);
        close(fd_in);
        return 1;
    }

    char *buffer = malloc(BUFFER_SIZE);
    if (buffer == NULL) {
        fprintf(stderr, "Error: Could not allocate memory\n");
        close(fd_in);
        return 1;
    }

    int fd_out = open(output, O_WRONLY | O_CREAT | O_TRUNC, st.st_mode);
    if (fd_out == -1) {
        fprintf(stderr, "Error: Could not open output file '%s'\n", output);
        free(buffer);
        close(fd_in);
        return 1;
    }

    int bytes_read = 0;
    while ((bytes_read = read(fd_in, buffer, BUFFER_SIZE)) > 0) {
        int bytes_written = write(fd_out, buffer, bytes_read);
        if (bytes_written!= bytes_read) {
            fprintf(stderr, "Error: Could not write to output file '%s'\n", output);
            free(buffer);
            close(fd_in);
            close(fd_out);
            return 1;
        }
    }

    if (bytes_read == -1) {
        fprintf(stderr, "Error: Could not read from input file '%s'\n", filename);
        free(buffer);
        close(fd_in);
        close(fd_out);
        return 1;
    }

    free(buffer);
    close(fd_in);
    close(fd_out);

    return 0;
}