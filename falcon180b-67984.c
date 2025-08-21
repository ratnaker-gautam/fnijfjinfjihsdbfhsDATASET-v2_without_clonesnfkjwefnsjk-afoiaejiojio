//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open input file %s\n", argv[1]);
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: could not open output file %s\n", argv[2]);
        fclose(input_file);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        // Convert color code
        char *color_code_start = strstr(line, "\\#");
        if (color_code_start!= NULL) {
            *color_code_start = '\0';
            char *color_code_end = strstr(color_code_start + 1, ",");
            if (color_code_end!= NULL) {
                *color_code_end = '\0';
                char color_code[8];
                strncpy(color_code, color_code_start + 1, 7);
                color_code[7] = '\0';

                // Convert hex to decimal
                int red = 0, green = 0, blue = 0;
                if (sscanf(color_code, "%02x%02x%02x", &red, &green, &blue) == 3) {
                    sprintf(color_code, "%d,%d,%d", red, green, blue);
                } else {
                    printf("Error: invalid color code %s\n", color_code);
                }

                // Write to output file
                fprintf(output_file, "%s\n", line);
            } else {
                printf("Error: invalid color code %s\n", color_code_start);
            }
        } else {
            // Write to output file
            fprintf(output_file, "%s\n", line);
        }
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}