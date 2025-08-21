//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT_LEVEL 10

// Function to print indentation based on the current level
void printIndentation(int level) {
    for (int i = 0; i < level; i++) {
        printf("\t");  // using tab for indentation
    }
}

// Main beautification function
void beautifyHTML(FILE *inputFile, FILE *outputFile) {
    char line[MAX_LINE_LENGTH];
    int indentLevel = 0;
    int inComment = 0; // Flag to check if we are inside a comment
    int inTag = 0; // Flag to check if we are inside a tag

    while (fgets(line, sizeof(line), inputFile)) {
        char *ptr = line;
        
        while (*ptr) {
            // Check for comment start
            if (strncmp(ptr, "<!--", 4) == 0) {
                inComment = 1;
                printIndentation(indentLevel);
                fputs(ptr, outputFile);
                break;
            }

            // Check for comment end
            if (inComment) {
                if (strncmp(ptr, "-->", 3) == 0) {
                    inComment = 0;
                    printIndentation(indentLevel);
                    fputs(ptr, outputFile);
                    ptr += 3; // Move past the comment ending
                } else {
                    fputs(ptr, outputFile);
                    break;
                }
            }

            // Check for tag opening
            if (*ptr == '<') {
                if (*(ptr + 1) == '/') { // Closing tag case
                    indentLevel--; // Reduce indent level for closing tags
                    printIndentation(indentLevel);
                } else {
                    printIndentation(indentLevel);
                    indentLevel++; // Increase indent level for opening tags
                }
                inTag = 1; // We are now inside a tag
                fputc(*ptr++, outputFile);
                continue;
            }

            // Check for tag closing
            if (inTag && *ptr == '>') {
                fputc(*ptr++, outputFile);
                inTag = 0; // Exiting tag context
                fputc('\n', outputFile); // Go to new line after tag
                continue;
            }

            // Regular character
            fputc(*ptr++, outputFile);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input.html> <output.html>\n", argv[0]);
        return 1; // Return error for incorrect usage
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (!inputFile) {
        perror("Error opening input file");
        return 1; // Return error if input file cannot be opened
    }

    FILE *outputFile = fopen(argv[2], "w");
    if (!outputFile) {
        perror("Error opening output file");
        fclose(inputFile);
        return 1; // Return error if output file cannot be created
    }

    // Beautify the input HTML file
    beautifyHTML(inputFile, outputFile);

    // Close the files
    fclose(inputFile);
    fclose(outputFile);

    printf("HTML beautification complete! Check the output file: %s\n", argv[2]);
    return 0; // Success
}