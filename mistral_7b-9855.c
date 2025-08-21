//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void print_hex(unsigned char hex) {
    if (hex >= 0x10)
        printf(" %c", hex + 0x27 - 0x10);
    else
        printf(" %02x", hex);
}

void hex_string_to_bin(char *hex, unsigned char *bin, int length) {
    int i, j;
    for (i = 0; i < length; ++i) {
        if (hex[i] == ' ') {
            bin[i / 2] = bin[i / 2] << 1;
            continue;
        }

        hex[i] = toupper(hex[i]);
        j = hex[i] - 'A' + 0x0A;
        if (i % 2)
            bin[i / 2] |= j << 4;
        else
            bin[i / 2] = j;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <hexadecimal string> <output file>\n", argv[0]);
        return 1;
    }

    int length = strlen(argv[1]);
    unsigned char bin[length / 2];

    if (length % 2) {
        printf("Error: Hexadecimal string must have even length.\n");
        return 1;
    }

    hex_string_to_bin(argv[1], bin, length);

    FILE *fp = fopen(argv[2], "wb");
    if (!fp) {
        perror("Error opening output file.");
        return 1;
    }

    fwrite(bin, sizeof(bin), 1, fp);
    fclose(fp);

    printf("Converted hexadecimal string \"%s\" to binary and saved it to \"%s\"\n", argv[1], argv[2]);

    for (int i = 0; i < length / 2; ++i) {
        print_hex(bin[i] >> 4);
        print_hex(bin[i] & 0xF);
        printf(" ");
    }

    if (length % 2) {
        print_hex(bin[length / 2] >> 4);
        printf(" %02x", bin[length / 2] & 0xF);
    }

    printf("\n");

    return 0;
}

/* vim: set ts=4 sw=4 et: */