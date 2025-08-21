//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define HEX_CHARS "0123456789ABCDEF"

int main(int argc, char *argv[]) {
    FILE *input_file = NULL;
    FILE *output_file = NULL;
    char line[MAX_LINE];
    char hex_line[MAX_LINE];
    char *token = NULL;
    int line_num = 0;

    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    while (fgets(line, MAX_LINE, input_file)!= NULL) {
        line_num++;
        token = strtok(line, " \n\r\t");
        while (token!= NULL) {
            if (isxdigit(token[0]) && isxdigit(token[1])) {
                // Convert hex to ascii
                hex_line[0] = token[0];
                hex_line[1] = token[1];
                hex_line[2] = '\0';
                fprintf(output_file, "%c", (int) strtol(hex_line, NULL, 16));
            } else {
                // Leave non-hex characters as is
                fprintf(output_file, "%s ", token);
            }
            token = strtok(NULL, " \n\r\t");
        }
        fprintf(output_file, "\n");
    }

    fclose(input_file);
    fclose(output_file);

    printf("Conversion complete. %d lines processed.\n", line_num);

    return 0;
}