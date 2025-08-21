//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define INDENT_SIZE 4

void beautify_html(FILE *input, FILE *output) {
    char buffer[BUFFER_SIZE];
    int indent_level = 0;
    int in_tag = 0;
    int i;

    while (fgets(buffer, BUFFER_SIZE, input)) {
        for (i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == '<') {
                if (buffer[i + 1] == '/') {
                    // Closing tag
                    indent_level--;
                    fprintf(output, "\n%*s", indent_level * INDENT_SIZE, "");
                } else {
                    // Opening tag
                    fprintf(output, "\n%*s", indent_level * INDENT_SIZE, "");
                    indent_level++;
                }
                in_tag = 1;
            }
            if (in_tag && (buffer[i] == '>' || buffer[i + 1] == '\0')) {
                // End of tag
                fwrite(buffer + i, sizeof(char), 1, output);
                in_tag = 0;
            } else if (!in_tag) {
                // Regular character
                fwrite(buffer + i, sizeof(char), 1, output);
            }
        }
    }
}

void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <input_file.html> <output_file.html>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    beautify_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("HTML beautification completed successfully!\n");

    return EXIT_SUCCESS;
}