//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK_SIZE 1024

unsigned int checksum(const void *data, size_t size) {
    unsigned int sum = 0;
    const unsigned char *bytes = data;

    for (size_t i = 0; i < size; i++) {
        if (i % 2 == 0) {
            sum += bytes[i] << 8;
        } else {
            sum += bytes[i];
        }
    }

    return sum;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (size % CHUNK_SIZE != 0) {
        fprintf(stderr, "File size is not a multiple of %d\n", CHUNK_SIZE);
        fclose(file);
        return EXIT_FAILURE;
    }

    unsigned int total_checksum = 0;

    for (size_t i = 0; i < size; i += CHUNK_SIZE) {
        unsigned char buffer[CHUNK_SIZE];
        size_t bytes_read = fread(buffer, 1, CHUNK_SIZE, file);
        if (bytes_read != CHUNK_SIZE) {
            perror("fread");
            fclose(file);
            return EXIT_FAILURE;
        }

        unsigned int checksum_chunk = checksum(buffer, bytes_read);
        total_checksum += checksum_chunk;
    }

    fclose(file);

    printf("Checksum: %u\n", total_checksum);

    return EXIT_SUCCESS;
}