//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

#define CHUNK_SIZE 1024

void print_checksum(unsigned char *buffer, size_t size) {
    unsigned char checksum = 0;
    for (size_t i = 0; i < size; ++i) {
        checksum ^= buffer[i];
    }
    printf("Checksum for file: 0x%x\n", checksum);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(1);
    }

    char buffer[CHUNK_SIZE];
    ssize_t bytes_read;
    unsigned char checksum[CHUNK_SIZE]; // Buffer to store checksum bytes
    size_t checksum_index = 0;

    while ((bytes_read = read(fd, buffer, CHUNK_SIZE)) > 0) {
        for (size_t i = 0; i < bytes_read; ++i) {
            checksum[checksum_index] ^= buffer[i];
            if (++checksum_index >= CHUNK_SIZE) {
                print_checksum(checksum, checksum_index);
                checksum_index = 0;
            }
        }
    }

    if (checksum_index > 0) {
        print_checksum(checksum, checksum_index);
    }

    close(fd);
    return 0;
}