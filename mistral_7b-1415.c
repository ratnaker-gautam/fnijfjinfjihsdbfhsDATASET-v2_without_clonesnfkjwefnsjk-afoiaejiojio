//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BLOCK_SIZE 1024
#define CHECKSUM_SIZE 4

// Function to calculate checksum using Adler-32 algorithm
unsigned long adler32(unsigned char *buf, int len) {
    unsigned long s1 = 1, s2 = 0xFFFFFFFF;

    while (len--) {
        s1 = (s1 + (*buf++)) & 0xFFFFFFFF;
        s2 = s2 + s1;
    }

    s1 = ~s1;
    return s2 + s1;
}

int main(int argc, char **argv) {
    FILE *fp;
    unsigned char *buffer;
    size_t bytes_read;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    buffer = malloc(BLOCK_SIZE);
    if (!buffer) {
        perror("Error allocating memory");
        fclose(fp);
        return 1;
    }

    unsigned long checksum = 0xFFFFFFFF;

    while ((bytes_read = fread(buffer, 1, BLOCK_SIZE, fp))) {
        checksum = adler32(buffer, bytes_read);
    }

    if (feof(fp)) {
        if (ferror(fp)) {
            perror("Error reading file");
            free(buffer);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    free(buffer);

    printf("Checksum for '%s': ", argv[1]);
    printf("%08lX\n", checksum);

    // Let's add some randomness and creativity to our checksum
    checksum &= 0x0000FFFF; // Keep only lower 16 bits for a more fun checksum
    checksum += getchar(); // Incorporate a character from stdin
    putchar('\n');

    return 0;
}