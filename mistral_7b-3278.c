//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024
#define CHECKSUM_SIZE 4

void my_checksum(unsigned char *buffer, size_t size, unsigned short *checksum) {
    *checksum = 0xFFFF;
    size_t i;

    for (i = 0; i < size; ++i) {
        *checksum = ( (*checksum) & 0xFFFF ) ^ buffer[i];
    }

    *checksum = ( (*checksum) & 0xFFFF );
}

int main(int argc, char *argv[]) {
    unsigned short checksum;
    unsigned char buffer[MAX_BUFFER_SIZE];
    size_t buffer_size = 0;

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "rb");

    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (!feof(file)) {
        size_t bytes_read = fread(buffer, sizeof(unsigned char), MAX_BUFFER_SIZE, file);
        buffer_size += bytes_read;

        if (bytes_read < MAX_BUFFER_SIZE) {
            break;
        }

        my_checksum(buffer, bytes_read, &checksum);
    }

    fclose(file);

    printf("Checksum for file '%s': ", argv[1]);
    for (int i = 0; i < CHECKSUM_SIZE * 2; ++i) {
        printf("%.2X", (unsigned char) (checksum >> (i * 8) & 0xFF));
    }
    printf("\n");

    return EXIT_SUCCESS;
}