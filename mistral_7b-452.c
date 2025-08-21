//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define HASH_SIZE 1024
#define ROTATE_LEFT(x, n) ((x << n) | (x >> (32 - n)))

unsigned long long rolling_hash(const char *str, size_t len, unsigned long long seed) {
    unsigned long long hash = seed;
    for (size_t i = 0; i < len; ++i) {
        hash = ROTATE_LEFT(hash, 5) + hash * 33 + str[i];
    }
    return hash;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    struct stat st;
    if (fstat(fd, &st) < 0) {
        perror("Error getting file statistics");
        close(fd);
        return 1;
    }

    char buffer[4096];
    unsigned long long hash = 0xdeadbeefdeadbeefULL;
    size_t bytes_read;

    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        hash = rolling_hash(buffer, bytes_read, hash);
    }

    close(fd);

    printf("File checksum: %llx\n", hash);

    return 0;
}