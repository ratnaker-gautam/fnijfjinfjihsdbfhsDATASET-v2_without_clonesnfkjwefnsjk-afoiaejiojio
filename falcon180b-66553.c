//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE 1000

void shift_shape(char *line, int shape) {
    int i, j;
    for (i = 0, j = strlen(line) - 1; i < j; i++, j--) {
        char temp = line[i];
        line[i] = line[j];
        line[j] = temp;
    }
}

int main(int argc, char *argv[]) {
    FILE *input_file, *output_file;
    char line[MAX_LINE];
    char hex_line[MAX_LINE * 3];
    int shape = 0;

    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Unable to open input file.\n");
        return 1;
    }

    output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Unable to open output file.\n");
        fclose(input_file);
        return 1;
    }

    while (fgets(line, MAX_LINE, input_file)!= NULL) {
        int line_len = strlen(line);
        int hex_len = line_len * 3;
        int i;

        // Convert line to uppercase
        for (i = 0; i < line_len; i++) {
            line[i] = toupper(line[i]);
        }

        // Convert line to hexadecimal
        for (i = 0; i < line_len; i++) {
            sprintf(&hex_line[i * 3], "%02X ", (unsigned char) line[i]);
        }

        // Shift the shape of the hexadecimal line
        for (i = 0; i < hex_len - 2; i += 3) {
            if (shape == 0) {
                shift_shape(&hex_line[i], 1);
            } else if (shape == 1) {
                shift_shape(&hex_line[i], 2);
            } else if (shape == 2) {
                shift_shape(&hex_line[i], 3);
            }
        }

        // Write hexadecimal line to output file
        fprintf(output_file, "%s\n", hex_line);

        // Reset shape for next line
        shape = (shape + 1) % 3;
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}