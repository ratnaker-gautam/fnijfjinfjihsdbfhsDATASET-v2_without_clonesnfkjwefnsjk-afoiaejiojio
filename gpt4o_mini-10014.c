//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 10

void beautify_html(const char *input_filename, const char *output_filename) {
    FILE *input_file = fopen(input_filename, "r");
    if (input_file == NULL) {
        fprintf(stderr, "Could not open input file: %s\n", input_filename);
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        fprintf(stderr, "Could not open output file: %s\n", output_filename);
        fclose(input_file);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    char indent[MAX_INDENT + 1];
    memset(indent, ' ', MAX_INDENT);
    indent[MAX_INDENT] = '\0';

    while (fgets(line, sizeof(line), input_file)) {
        char *pos = line;
        
        while (*pos) {
            if (*pos == '<') {
                // Handle opening tags
                if (*(pos + 1) != '/') {
                    fprintf(output_file, "%s", indent);
                    fprintf(output_file, "%s", pos);
                    indent_level++;
                    pos = strchr(pos, '>') + 1;  // Move past the tag
                    break;
                }
                // Handle closing tags
                else {
                    indent_level--;
                    if (indent_level < 0) indent_level = 0;  // Prevent negative indentation
                    fprintf(output_file, "%s", indent);
                    fprintf(output_file, "%s", pos);
                    pos = strchr(pos, '>') + 1;  // Move past the tag
                    break;
                }
            }
            else {
                // Output text until next tag
                fprintf(output_file, "%s", indent);
                fprintf(output_file, "%s", pos);
                break;
            }
        }
        
        // Adjust indentation
        for (int i = 0; i < indent_level && i < MAX_INDENT; i++) {
            fprintf(output_file, " ");
        }
    }

    fclose(input_file);
    fclose(output_file);
    printf("Beautification complete. Output written to: %s\n", output_filename);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);
    return EXIT_SUCCESS;
}