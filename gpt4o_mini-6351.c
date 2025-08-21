//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENTATION "  "

void beautify_line(char *line, FILE *output) {
    int indent_level = 0;
    char *ptr = line;

    while (*ptr) {
        if (*ptr == '{') {
            fprintf(output, "\n%s%s", INDENTATION, ptr);
            indent_level++;
            for (int i = 0; i < indent_level; i++) {
                fprintf(output, "%s", INDENTATION);
            }
        } else if (*ptr == '}') {
            indent_level--;
            fprintf(output, "\n");
            for (int i = 0; i < indent_level; i++) {
                fprintf(output, "%s", INDENTATION);
            }
            fprintf(output, "%s", ptr);
        } else {
            fprintf(output, "%c", *ptr);
        }
        ptr++;
    }
}

void beautify_html(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), input)) {
        beautify_line(line, output);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file.html> <output_file.html>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        perror("Error opening input file");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        return 1;
    }

    beautify_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("Beautification complete, check %s for results!\n", argv[2]);
    return 0;
}