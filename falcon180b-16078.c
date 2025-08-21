//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define HEX_TABLE_SIZE 16

static const char hex_table[HEX_TABLE_SIZE] = "0123456789ABCDEF";

int main(int argc, char *argv[]) {
    FILE *input_file, *output_file;
    char input_line[MAX_LINE_LENGTH];
    char hex_output[MAX_LINE_LENGTH * 2 + 1];
    int input_line_length;
    int i, j;

    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening input file: %s\n", argv[1]);
        return 1;
    }

    output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        fprintf(stderr, "Error opening output file: %s\n", argv[2]);
        fclose(input_file);
        return 1;
    }

    while (fgets(input_line, MAX_LINE_LENGTH, input_file)!= NULL) {
        input_line_length = strlen(input_line);
        for (i = 0, j = 0; i < input_line_length; i++) {
            if (isxdigit(input_line[i])) {
                hex_output[j++] = input_line[i];
            } else {
                sprintf(&hex_output[j], "%02X", input_line[i]);
                j += 2;
            }
        }
        hex_output[j] = '\0';
        fprintf(output_file, "%s\n", hex_output);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}