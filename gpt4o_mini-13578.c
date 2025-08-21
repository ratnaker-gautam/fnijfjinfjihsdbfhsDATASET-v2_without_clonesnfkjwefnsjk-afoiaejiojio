//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 512
#define MAX_INDENT 256

// Function to check if a character is a valid HTML tag
int isTagCharacter(char ch) {
    return (ch == '<' || ch == '>');
}

// Function to beautify HTML recursively
void beautifyHTML(FILE *input, FILE *output, int indentLevel, char *line) {
    if (fgets(line, MAX_LINE_LENGTH, input) == NULL) {
        return; // Base case: End of file
    }

    // Trim leading whitespace
    while (*line && isspace((unsigned char)*line)) {
        line++;
    }

    // Calculate indentation spaces
    char indent[MAX_INDENT] = {0};
    if (indentLevel > 0) {
        memset(indent, ' ', indentLevel * 4); // 4 spaces per indent level
    }

    // Output the current line with indentation
    fprintf(output, "%s%s", indent, line);

    // Check for opening and closing tags to adjust indentation
    char *ptr = line;
    while (*ptr) {
        if (*ptr == '<') {
            // Check if it's a closing tag
            if (*(ptr + 1) == '/') {
                // Closing tag, decrease indent level
                indentLevel--;
            } else {
                // Opening tag, increase indent level
                indentLevel++;
            }

            // Move to the end of the tag
            while (*ptr && *ptr != '>') {
                ptr++;
            }
        }
        ptr++;
    }

    // Recursive call to handle next line
    beautifyHTML(input, output, indentLevel, line);
}

// Main function to initiate the beautification process
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file.html> <output_file.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (!inputFile) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *outputFile = fopen(argv[2], "w");
    if (!outputFile) {
        perror("Error opening output file");
        fclose(inputFile);
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];

    // Call the beautifier function
    beautifyHTML(inputFile, outputFile, 0, line);

    // Cleanup
    fclose(inputFile);
    fclose(outputFile);

    printf("Beautification completed successfully!\n");

    return EXIT_SUCCESS;
}