//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    unsigned char byte[3];
    char hex[3][2];
} triplet;

void binary_to_hex(unsigned char binary[3], triplet *result) {
    int i;
    unsigned char b;
    char hex_digits[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

    for (i = 0; i < 3; i++) {
        b = binary[i] >> 4;
        result->hex[i][0] = hex_digits[b];
        b = binary[i] & 0xF;
        result->hex[i][1] = hex_digits[b];
    }
}

void print_triplet(triplet triplet) {
    int i;

    for (i = 0; i < 3; i++) {
        printf(" %s", triplet.hex[i]);
    }

    printf(" ");
}

int main(int argc, char *argv[]) {
    unsigned int binary;
    triplet triplet[4];
    int i, j;

    if (argc != 2) {
        printf("Usage: %s <binary number as a string>\n", argv[0]);
        return 1;
    }

    binary = strtoul(argv[1], NULL, 2);

    for (i = 0; i < 8; i++) {
        triplet[i / 3].byte[i % 3] = (binary >> (28 - (3 * i % 3))) & 0xFF;
        binary <<= 3;
    }

    for (i = 0; i < 4; i++) {
        binary_to_hex(triplet[i].byte, &triplet[i]);
        print_triplet(triplet[i]);
    }

    printf(" = %llx\n", binary);

    return 0;
}

// Romantic style comment
// This binary number converter is like a lover, carefully deciphering the binary code of your affectionate messages,
// revealing the hidden hexadecimal symbols that represent the deepest emotions.