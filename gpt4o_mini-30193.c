//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

void beautifyHTML(char *line) {
    char beautified[MAX_LINE_LENGTH];
    int indentLevel = 0;
    int inComment = 0;
    int inTag = 0;
    int i, j = 0;

    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] == '<') {
            if (line[i + 1] == '/') {
                indentLevel--;
                inTag = 1;
            } else if (line[i + 1] == '!' || (line[i + 1] == '?' && line[i + 2] == 'x')) {
                inComment = 1;
            } else {
                indentLevel++;
                inTag = 1;
            }

            // Add newline and indentation before the tag
            if (j > 0) {
                beautified[j++] = '\n';
                for (int k = 0; k < indentLevel; k++) {
                    beautified[j++] = ' ';
                    beautified[j++] = ' ';
                }
            }
            beautified[j++] = line[i];
        } else if (line[i] == '>') {
            beautified[j++] = line[i];
            if (inComment && line[i - 1] == '-') {
                inComment = 0;
            } else if (inTag) {
                inTag = 0;
                beautified[j++] = '\n';
                for (int k = 0; k < indentLevel; k++) {
                    beautified[j++] = ' ';
                    beautified[j++] = ' ';
                }
            }
        } else {
            if (inComment) {
                beautified[j++] = line[i];
            } else if (line[i] != '\n') {
                beautified[j++] = line[i];
            }
        }
    }
    beautified[j] = '\0';
    strcpy(line, beautified);
}

void readHTMLFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        beautifyHTML(line);
        printf("%s", line);
    }

    fclose(file);
}

void writeBeautifiedHTML(const char *filename) {
    // TODO: Store beautified content in another file if needed.
    printf("Function to write to output file is not implemented yet.\n");
    // Future implementation could redirect output to a beautified file.
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    readHTMLFile(argv[1]);
    writeBeautifiedHTML(argv[1]); // For further implementation if needed.

    return EXIT_SUCCESS;
}