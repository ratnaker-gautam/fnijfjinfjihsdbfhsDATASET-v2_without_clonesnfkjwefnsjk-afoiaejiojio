//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdint.h>

#define CHECKSUM_SIZE 32
#define BLOCK_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

uint8_t read_byte(int fd) {
    uint8_t byte;
    ssize_t bytes_read = read(fd, &byte, 1);
    if (bytes_read != 1) {
        error("Error reading byte");
    }
    return byte;
}

void checksum_file(const char *filename) {
    int fd;
    uint8_t checksum[CHECKSUM_SIZE];
    uint8_t buffer[BLOCK_SIZE];
    size_t i;

    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        error("Error opening file");
    }

    memset(checksum, 0, CHECKSUM_SIZE);

    while (1) {
        ssize_t bytes_read = read(fd, buffer, BLOCK_SIZE);
        if (bytes_read == 0) {
            break;
        }

        for (i = 0; i < bytes_read; ++i) {
            checksum[i % CHECKSUM_SIZE] ^= buffer[i];
        }
    }

    close(fd);

    for (i = 0; i < CHECKSUM_SIZE; ++i) {
        printf("%02X", checksum[i]);
    }
    printf("\n");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    checksum_file(argv[1]);

    return EXIT_SUCCESS;
}