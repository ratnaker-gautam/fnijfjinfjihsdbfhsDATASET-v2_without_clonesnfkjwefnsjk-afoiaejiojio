//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define HEX_DIGITS "0123456789ABCDEF"

typedef struct {
    char *hex;
    char *binary;
} hex_binary_t;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    hex_binary_t hex_binary;

    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    hex_binary.hex = malloc(MAX_LINE_SIZE);
    hex_binary.binary = malloc(MAX_LINE_SIZE * 2);

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        if (strlen(line) > 2 && line[0] == '0' && (line[1] == 'x' || line[1] == 'X')) {
            strncpy(hex_binary.hex, line + 2, strlen(line) - 2);
            hex_binary.hex[strlen(line) - 2] = '\0';

            hex_to_binary(hex_binary.hex, hex_binary.binary);

            printf("Hexadecimal: %s\n", hex_binary.hex);
            printf("Binary:      %s\n\n", hex_binary.binary);
        }
    }

    fclose(fp);

    free(hex_binary.hex);
    free(hex_binary.binary);

    return 0;
}

void hex_to_binary(char *hex, char *binary) {
    int len = strlen(hex);
    int i;

    for (i = 0; i < len; i++) {
        char c = hex[i];

        if (strchr(HEX_DIGITS, c) == NULL) {
            printf("Error: invalid hexadecimal character: %c\n", c);
            exit(1);
        }

        int digit = strchr(HEX_DIGITS, c) - HEX_DIGITS;
        sprintf(binary + i * 4, "%04X", digit);
    }
}