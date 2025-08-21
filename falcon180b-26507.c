//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEX_LENGTH 1000
#define MAX_HEX_PER_LINE 16

typedef enum {
    HEX_UPPER,
    HEX_LOWER
} HexCase;

void print_hex(unsigned char *data, int length, HexCase case_type) {
    char hex[MAX_HEX_LENGTH];
    int i;

    for (i = 0; i < length; i++) {
        sprintf(hex + (i * 3), "%02X ", data[i]);
    }

    if (case_type == HEX_UPPER) {
        for (i = 0; i < strlen(hex); i++) {
            if (hex[i] >= 'a' && hex[i] <= 'f') {
                hex[i] = hex[i] - 'a' + 'A';
            }
        }
    } else {
        for (i = 0; i < strlen(hex); i++) {
            if (hex[i] >= 'A' && hex[i] <= 'F') {
                hex[i] = hex[i] - 'A' + 'a';
            }
        }
    }

    printf("%s\n", hex);
}

int main(int argc, char **argv) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file: %s\n", argv[2]);
        fclose(input_file);
        return 1;
    }

    unsigned char buffer[MAX_HEX_PER_LINE];
    int bytes_read;

    while ((bytes_read = fread(buffer, 1, MAX_HEX_PER_LINE, input_file)) > 0) {
        print_hex(buffer, bytes_read, HEX_UPPER);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}