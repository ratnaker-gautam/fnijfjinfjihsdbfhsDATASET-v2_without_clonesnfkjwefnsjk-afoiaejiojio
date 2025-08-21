//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BUF_SIZE 4096

void gzip_compress(char *in_filename, char *out_filename) {
    int fd_in, fd_out;
    char buf[BUF_SIZE];
    struct stat st;

    fd_in = open(in_filename, O_RDONLY);
    if (fd_in == -1) {
        fprintf(stderr, "Error opening input file\n");
        return;
    }

    fd_out = open(out_filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd_out == -1) {
        fprintf(stderr, "Error opening output file\n");
        return;
    }

    stat(in_filename, &st);
    if (st.st_size > BUF_SIZE) {
        fprintf(stderr, "Error: Input file too large\n");
        return;
    }

    while (fstat(fd_in, &st) == 0) {
        ssize_t read_bytes = read(fd_in, buf, BUF_SIZE);
        if (read_bytes == -1) {
            fprintf(stderr, "Error reading input file\n");
            return;
        }
        ssize_t written_bytes = write(fd_out, buf, read_bytes);
        if (written_bytes == -1) {
            fprintf(stderr, "Error writing output file\n");
            return;
        }
    }

    close(fd_in);
    close(fd_out);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <input_filename> <output_filename>\n", argv[0]);
        return 1;
    }

    gzip_compress(argv[1], argv[2]);

    return 0;
}