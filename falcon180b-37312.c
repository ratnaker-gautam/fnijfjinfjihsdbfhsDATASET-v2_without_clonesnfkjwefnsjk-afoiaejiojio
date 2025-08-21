//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 7

typedef struct {
    char *hex;
    int value;
} ColorCode;

ColorCode color_codes[] = {
    {"#000000", 0},
    {"#000033", 1},
    {"#000066", 2},
    {"#000099", 3},
    {"#0000CC", 4},
    {"#0000FF", 5},
    {"#006699", 6},
    {"#0099CC", 7},
    {"#00CCFF", 8},
    {"#3399CC", 9},
    {"#66CCFF", 10},
    {"#99CCFF", 11},
    {"#CCCCCC", 12},
    {"#CCCCFF", 13},
    {"#CCEECC", 14},
    {"#CCFFCC", 15}
};

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    char line[MAX_CODE_LENGTH + 1];
    while (fgets(line, MAX_CODE_LENGTH + 1, input_file)!= NULL) {
        ColorCode *color_code = NULL;
        for (int i = 0; i < sizeof(color_codes) / sizeof(ColorCode); i++) {
            if (strcmp(color_codes[i].hex, line) == 0) {
                color_code = &color_codes[i];
                break;
            }
        }

        if (color_code == NULL) {
            printf("Invalid color code: %s\n", line);
            continue;
        }

        fprintf(output_file, "%s\n", color_code->hex);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}