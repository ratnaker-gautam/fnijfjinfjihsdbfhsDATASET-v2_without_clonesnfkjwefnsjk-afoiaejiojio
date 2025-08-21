//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdint.h>

#define HEX_STR_SIZE 32

void decode_hex(const char *str, uint8_t *buf, size_t len) {
    size_t i;
    for (i = 0; i < len; i++) {
        uint8_t byte = 0;
        int nib1_idx = 0, nib2_idx = 0;

        if (isxdigit(*str)) {
            nib1_idx = toupper(*str++) - '0';
            if (isxdigit(*str))
                nib2_idx = toupper(*str++) - '0';
            else
                nib2_idx = toupper(*str) - 'A' + 0x0A;

            byte = (nib1_idx << 4) | nib2_idx;
        }

        buf[i] = byte;
    }
}

void print_hex(const uint8_t *buf, size_t len) {
    size_t i;
    for (i = 0; i < len; i++) {
        printf("%.2X", buf[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_hex_str> <output_bin_file>\n", argv[0]);
        return 1;
    }

    size_t hex_str_len = strlen(argv[1]);
    if ((hex_str_len % 2) != 0) {
        fprintf(stderr, "Error: Invalid Hex string length.\n");
        return 1;
    }

    uint8_t input_hex[hex_str_len / 2];
    decode_hex(argv[1], input_hex, hex_str_len / 2);

    FILE *output_file = fopen(argv[2], "wb");
    if (!output_file) {
        perror("Error opening output file.\n");
        return 1;
    }

    fwrite(input_hex, sizeof(input_hex), 1, output_file);
    fclose(output_file);

    printf("Converted %s to %s.\n", argv[1], argv[2]);

    return 0;
}