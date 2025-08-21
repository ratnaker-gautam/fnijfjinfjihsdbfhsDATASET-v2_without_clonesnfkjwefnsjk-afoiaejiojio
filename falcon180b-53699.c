//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define HEX_NUM_CHARS "0123456789ABCDEF"

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)) {
        int line_len = strlen(line);
        if (line_len == 0 || line[line_len - 1]!= '\n') {
            printf("Error: Input file contains a line that is too long.\n");
            fclose(file);
            return 1;
        }

        char *hex_line = malloc(line_len * 2 + 1);
        if (!hex_line) {
            printf("Error: Out of memory.\n");
            fclose(file);
            return 1;
        }

        int hex_len = 0;
        for (int i = 0; i < line_len; i++) {
            char c = tolower(line[i]);
            if (isxdigit(c)) {
                hex_line[hex_len++] = c;
            } else if (isspace(c)) {
                continue;
            } else {
                printf("Error: Input file contains invalid characters.\n");
                free(hex_line);
                fclose(file);
                return 1;
            }
        }

        hex_line[hex_len] = '\0';
        printf("%s\n", hex_line);

        free(hex_line);
    }

    fclose(file);
    return 0;
}