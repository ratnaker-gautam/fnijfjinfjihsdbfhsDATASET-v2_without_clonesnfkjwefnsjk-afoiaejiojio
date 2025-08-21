//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define CHECKSUM_SIZE 4

unsigned char checksum[CHECKSUM_SIZE];

void calc_checksum(void *buffer, size_t length) {
    unsigned int c = 0;

    for (size_t i = 0; i < length; ++i) {
        c = (c << 8) | *(unsigned char*)(buffer + i);
        if (i && (i + 1) % BLOCK_SIZE == 0) {
            for (int j = 0; j < CHECKSUM_SIZE; ++j) {
                c = (c & 0xff) + (c >> 8);
                checksum[j] = c & 0xff;
            }
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *buffer = malloc(BLOCK_SIZE);
    if (!buffer) {
        perror("Error allocating memory");
        fclose(file);
        return 1;
    }

    size_t remaining = file_size;
    while (remaining > 0) {
        size_t to_read = (remaining > BLOCK_SIZE) ? BLOCK_SIZE : remaining;
        size_t bytes_read = fread(buffer, 1, to_read, file);
        if (bytes_read != to_read) {
            perror("Error reading file");
            free(buffer);
            fclose(file);
            return 1;
        }

        calc_checksum(buffer, to_read);
        remaining -= to_read;
    }

    for (int i = 0; i < CHECKSUM_SIZE; ++i) {
        printf("%02x", checksum[i]);
    }

    free(buffer);
    fclose(file);
    return 0;
}