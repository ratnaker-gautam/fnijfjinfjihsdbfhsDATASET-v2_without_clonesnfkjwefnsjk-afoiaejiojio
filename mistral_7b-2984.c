//MISTRAL-7B DATASET v1.0 Category: Bitwise operations ; Style: Linus Torvalds
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BITFLIP(x) ((x) ^ 0x55) /* Linus-style magic number */

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        die("open");
    }

    struct stat st;
    if (fstat(fd, &st) < 0) {
        die("fstat");
    }

    uint8_t *buf = malloc(st.st_size);
    if (!buf) {
        die("malloc");
    }

    ssize_t bytes_read = read(fd, buf, st.st_size);
    if (bytes_read < 0) {
        die("read");
    }

    close(fd);

    printf("Original file:\n");
    print_binary_data(stdout, buf, st.st_size);

    for (size_t i = 0; i < st.st_size; ++i) {
        buf[i] = BITFLIP(buf[i]);
    }

    int new_fd = open(argv[1], O_WRONLY);
    if (new_fd < 0) {
        die("open for writing");
    }

    ssize_t bytes_written = write(new_fd, buf, st.st_size);
    if (bytes_written < 0) {
        die("write");
    }

    close(new_fd);

    printf("\nFlipped file:\n");
    print_binary_data(stdout, buf, st.st_size);

    free(buf);

    return 0;
}

void print_binary_data(FILE *stream, const uint8_t *data, size_t size) {
    for (size_t i = 0; i < size; ++i) {
        fprintf(stream, "%02hhx", data[i]);
        if (i < size - 1) {
            fprintf(stream, " ");
        }
    }
    fprintf(stream, "\n");
}