//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 7 // maximum length of color code

typedef struct {
    char *name; // color name
    char code[MAX_CODE_LENGTH]; // color code
} Color;

Color colors[] = {
    {"black", "\033[30m"},
    {"red", "\033[31m"},
    {"green", "\033[32m"},
    {"yellow", "\033[33m"},
    {"blue", "\033[34m"},
    {"magenta", "\033[35m"},
    {"cyan", "\033[36m"},
    {"white", "\033[37m"},
    {"reset", "\033[0m"}
};

int num_colors = sizeof(colors) / sizeof(Color);

void print_usage() {
    printf("Usage: color_code_converter [input_file] [output_file]\n");
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        print_usage();
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        int len = strlen(line);
        char *pos = line;
        while ((pos = strchr(pos, '~'))!= NULL) {
            int code_len = strlen(pos + 1);
            if (code_len > MAX_CODE_LENGTH) {
                printf("Error: color code too long.\n");
                fclose(input_file);
                fclose(output_file);
                return 1;
            }

            Color *color = NULL;
            for (int i = 0; i < num_colors; i++) {
                if (strcmp(colors[i].code, pos + 1) == 0) {
                    color = &colors[i];
                    break;
                }
            }

            if (color == NULL) {
                printf("Error: invalid color code.\n");
                fclose(input_file);
                fclose(output_file);
                return 1;
            }

            fprintf(output_file, "%s%s", line, color->code);
            pos += code_len + 1;
        }

        fprintf(output_file, "%s", line + len - strlen(line));
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}