//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 50

void beautifyHTML(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    int indentLevel = 0;
    int insideTag = 0;

    while (fgets(line, sizeof(line), input)) {
        char *ptr = line;
        while (*ptr != '\0') {
            // Handle opening tags
            if (*ptr == '<' && (*(ptr + 1) != '/')) {
                if (insideTag) {
                    // If we are inside a tag already, new line is needed for readability
                    fputc('\n', output);
                }
                // Write current indent level
                for (int i = 0; i < indentLevel; i++) {
                    fputc('\t', output);
                }
                // Write the opening tag
                while (*ptr != '>' && *ptr != '\0') {
                    fputc(*ptr++, output);
                }
                fputc(*ptr++, output); // write '>'
                insideTag = 1;
                indentLevel++;
            }
            // Handle closing tags
            else if (*ptr == '<' && (*(ptr + 1) == '/')) {
                // Reduce indentation level for closing tags
                indentLevel--;
                // Write the current indent level
                for (int i = 0; i < indentLevel; i++) {
                    fputc('\t', output);
                }
                // Write the closing tag
                while (*ptr != '>' && *ptr != '\0') {
                    fputc(*ptr++, output);
                }
                fputc(*ptr++, output); // write '>'
                insideTag = 1;
            }
            // Copy content between tags
            else if (*ptr != '\0') {
                if (!insideTag && *ptr != '\n') {
                    if (ptr > line && *(ptr - 1) == '>') {
                        fputc('\n', output); // new line after tag
                        for (int i = 0; i < indentLevel; i++) {
                            fputc('\t', output);
                        }
                    }
                    fputc(*ptr, output);
                }
                if (*ptr == '>') {
                    insideTag = 0; // we are no longer inside a tag
                }
                ptr++;
            }
        }
        fputc('\n', output); // End of line
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input.html> <output.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        perror("Error opening output file");
        fclose(inputFile);
        return EXIT_FAILURE;
    }

    beautifyHTML(inputFile, outputFile);

    fclose(inputFile);
    fclose(outputFile);

    printf("HTML beautification complete! Output written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}