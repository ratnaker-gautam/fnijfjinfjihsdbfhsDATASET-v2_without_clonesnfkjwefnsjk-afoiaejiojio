//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE_LENGTH 7

typedef struct {
    char *name;
    int value;
} color_code;

color_code color_codes[] = {
    {"black", 0},
    {"white", 7},
    {"red", 31},
    {"green", 32},
    {"yellow", 33},
    {"blue", 34},
    {"magenta", 35},
    {"cyan", 36},
    {"gray", 37},
    {"dark_gray", 90},
    {"light_red", 91},
    {"light_green", 92},
    {"light_yellow", 93},
    {"light_blue", 94},
    {"light_magenta", 95},
    {"light_cyan", 96},
    {"white", 97}
};

int num_color_codes = sizeof(color_codes) / sizeof(color_code);

void print_usage() {
    printf("Usage:./color_code_converter [input_file] [output_file]\n");
}

int main(int argc, char **argv) {
    if (argc!= 3) {
        print_usage();
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    char input_buffer[MAX_CODE_LENGTH + 1];
    char output_buffer[MAX_CODE_LENGTH + 1];

    while (fgets(input_buffer, MAX_CODE_LENGTH, input_file)!= NULL) {
        int i;
        for (i = 0; i < strlen(input_buffer); i++) {
            if (isdigit(input_buffer[i])) {
                int color_code_value = atoi(input_buffer + i);
                color_code *color_code_ptr = NULL;

                for (int j = 0; j < num_color_codes; j++) {
                    if (color_codes[j].value == color_code_value) {
                        color_code_ptr = &color_codes[j];
                        break;
                    }
                }

                if (color_code_ptr == NULL) {
                    printf("Error: Invalid color code '%s'.\n", input_buffer + i);
                    fclose(input_file);
                    fclose(output_file);
                    return 1;
                }

                strcpy(output_buffer, color_code_ptr->name);
            } else {
                strncat(output_buffer, input_buffer + i, 1);
            }
        }

        fputs(output_buffer, output_file);
        memset(output_buffer, 0, MAX_CODE_LENGTH + 1);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}