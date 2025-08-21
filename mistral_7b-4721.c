//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BLOCK_SIZE 256
#define CHECKSUM_SIZE 4

void my_checksum(unsigned char *buffer, size_t length) {
    unsigned int sum = 0;
    for (size_t i = 0; i < length; i++) {
        sum += buffer[i];
    }
    for (int i = 0; i < CHECKSUM_SIZE; i++) {
        sum = (sum >> 8) + (sum & 0xff);
    }
    for (int i = 0; i < CHECKSUM_SIZE; i++) {
        printf("%02x", (unsigned char)(sum >> (8 * (CHECKSUM_SIZE - i - 1)) & 0xff));
    }
    putchar('\n');
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    unsigned char buffer[BLOCK_SIZE];
    size_t bytes_read;

    printf("Checksum for file '%s':\n", argv[1]);

    do {
        bytes_read = fread(buffer, 1, BLOCK_SIZE, file);
        if (bytes_read > 0) {
            my_checksum(buffer, bytes_read);
        }
    } while (bytes_read == BLOCK_SIZE);

    if (ferror(file)) {
        perror("Error reading file");
        fclose(file);
        return 1;
    }

    fclose(file);

    return 0;
}