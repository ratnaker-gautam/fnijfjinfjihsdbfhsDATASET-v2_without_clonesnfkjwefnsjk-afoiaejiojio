//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 80
#define MAX_CHECKSUM_LENGTH 8
#define CHECKSUM_ALPHABET "0123456789ABCDEF"

void generate_checksum(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    unsigned char buffer[MAX_LINE_LENGTH];
    unsigned int checksum = 0;
    int bytes_read;

    while ((bytes_read = fread(buffer, sizeof(unsigned char), MAX_LINE_LENGTH, file)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            checksum += buffer[i];
        }
    }

    fclose(file);

    char checksum_str[MAX_CHECKSUM_LENGTH];
    int checksum_len = 0;

    while (checksum > 0) {
        int digit = checksum % 16;
        checksum /= 16;

        if (digit < 10) {
            checksum_str[checksum_len++] = digit + '0';
        } else {
            checksum_str[checksum_len++] = digit + 'A' - 10;
        }
    }

    printf("Checksum: %s\n", checksum_str);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    generate_checksum(argv[1]);

    return 0;
}