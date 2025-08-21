//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Calculate the checksum of a string using the Fletcher-16 algorithm.
uint16_t fletcher16(const char *str) {
    uint16_t sum1 = 0xffff, sum2 = 0xffff;

    while (*str) {
        sum1 = (sum1 + *str) % 0xffff;
        sum2 = (sum2 + sum1) % 0xffff;
        str++;
    }

    return (sum2 << 8) | sum1;
}

// Calculate the checksum of a file using the Fletcher-16 algorithm.
uint16_t fletcher16_file(const char *filename) {
    FILE *fp;
    uint16_t sum1 = 0xffff, sum2 = 0xffff;
    char buf[BUFSIZ];
    size_t bytes_read;

    if ((fp = fopen(filename, "rb")) == NULL) {
        perror("fopen");
        return 0;
    }

    while ((bytes_read = fread(buf, 1, BUFSIZ, fp)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            sum1 = (sum1 + buf[i]) % 0xffff;
            sum2 = (sum2 + sum1) % 0xffff;
        }
    }

    fclose(fp);

    return (sum2 << 8) | sum1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    uint16_t checksum = fletcher16_file(argv[1]);
    printf("Checksum: %04x\n", checksum);

    return EXIT_SUCCESS;
}