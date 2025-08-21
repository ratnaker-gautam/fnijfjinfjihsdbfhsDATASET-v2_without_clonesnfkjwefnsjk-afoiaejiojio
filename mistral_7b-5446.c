//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: all-encompassing
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 4096
#define CHECKSUM_SIZE 4

void checksum_update(uint32_t *sum, const void *data, size_t size) {
    const uint8_t *ptr = data;
    for (size_t i = 0; i < size; i++) {
        *sum = (*sum) ^ (*ptr++);
    }
}

int main() {
    int src_fd = open("input.bin", O_RDONLY);
    if (src_fd < 0) {
        perror("Error opening input file");
        return 1;
    }

    int dst_fd = open("output.bin", O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (dst_fd < 0) {
        perror("Error opening output file");
        close(src_fd);
        return 1;
    }

    uint32_t checksum = 0xFFFFFFFF;
    char buffer[BUF_SIZE];

    while (read(src_fd, buffer, BUF_SIZE) > 0) {
        checksum_update(&checksum, buffer, BUF_SIZE);
    }

    if (close(src_fd) < 0) {
        perror("Error closing input file");
        close(dst_fd);
        return 1;
    }

    write(dst_fd, &checksum, CHECKSUM_SIZE);

    if (close(dst_fd) < 0) {
        perror("Error closing output file");
        return 1;
    }

    printf("Checksum written to output.bin\n");

    return 0;
}