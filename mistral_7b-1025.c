//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <inttypes.h>

#define BLOCK_SIZE 4096
#define MAX_FILE_SIZE (1ULL << 32) // 4GB

typedef struct {
    uint8_t adler32[2];
} adler32_t;

void adler32_update(adler32_t *sum, const void *data, size_t len) {
    uint16_t s1, s2;

    const uint8_t *buf = data;
    size_t i;

    s1 = sum->adler32[0];
    s2 = sum->adler32[1];

    for (i = 0; i < len; i++) {
        buf++;

        s1 = (s1 + *buf) % 65521;
        s2 = (s2 + s1) % 65521;
    }

    sum->adler32[0] = s1;
    sum->adler32[1] = s2;
}

uint16_t adler32_checksum(const void *data, size_t len) {
    adler32_t sum = {0};

    adler32_update(&sum, data, len);

    return (sum.adler32[0] << 8 | sum.adler32[1]);
}

void print_checksum(const char *filename) {
    int fd;
    struct stat st;
    size_t read_bytes;
    char buffer[BLOCK_SIZE];

    if (stat(filename, &st) == -1) {
        perror("Error getting file size");
        return;
    }

    if (st.st_size > MAX_FILE_SIZE) {
        fprintf(stderr, "File size too large\n");
        return;
    }

    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    adler32_t checksum = {0};

    while ((read_bytes = read(fd, buffer, BLOCK_SIZE)) > 0) {
        adler32_update(&checksum, buffer, read_bytes);
    }

    close(fd);

    printf("Checksum for %s: ", filename);
    for (int i = 0; i < sizeof(checksum.adler32) / sizeof(uint16_t); i++) {
        printf("%04x", checksum.adler32[i]);
    }
    printf("\n");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    print_checksum(argv[1]);

    return 0;
}