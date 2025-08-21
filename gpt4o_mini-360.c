//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define INDENT_SIZE 4

void beautify_html(const char *inputFile, const char *outputFile) {
    FILE *input, *output;
    char buffer[BUFFER_SIZE];
    int indent_level = 0;
    int i;

    // Open input HTML file
    input = fopen(inputFile, "r");
    if (input == NULL) {
        fprintf(stderr, "Could not open file %s for reading.\n", inputFile);
        return;
    }

    // Open output file for writing the beautified HTML
    output = fopen(outputFile, "w");
    if (output == NULL) {
        fprintf(stderr, "Could not open file %s for writing.\n", outputFile);
        fclose(input);
        return;
    }

    // Read input file line by line
    while (fgets(buffer, BUFFER_SIZE, input) != NULL) {
        // Loop through each character to beautify
        for (i = 0; buffer[i] != '\0'; i++) {
            // Check for opening tags
            if (buffer[i] == '<' && buffer[i + 1] != '/') {
                // If it's an opening tag, increase the indent level
                fprintf(output, "%*s", indent_level * INDENT_SIZE, "");
                fwrite(&buffer[i], sizeof(char), 1, output);
                
                // Increment indent for next tags unless it is self-closing
                if (buffer[i + 1] != '!' && buffer[i + 1] != '?' && buffer[i + 1] != '/') {
                    indent_level++;
                }
            } 
            // Check for closing tags
            else if (buffer[i] == '<' && buffer[i + 1] == '/') {
                // If it's a closing tag, decrease the indent level
                indent_level--;
                // Proper indentation first
                fprintf(output, "%*s", indent_level * INDENT_SIZE, "");
                fwrite(&buffer[i], sizeof(char), 1, output);
            } 
            // Just write any other character
            else {
                fwrite(&buffer[i], sizeof(char), 1, output);
            }
            // Check for line breaks
            if (buffer[i] == '>') {
                fwrite("\n", sizeof(char), 1, output);
                break; // go to the next line
            }
        }
    }

    // Cleanup
    fclose(input);
    fclose(output);
    printf("You have beautified the HTML! Enjoy your well-formatted code! 🌈\n");
}

int main(int argc, char *argv[]) {
    // Check if the number of arguments is correct
    if (argc != 3) {
        printf("Usage: %s <input.html> <output.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Call the beautifier function
    beautify_html(argv[1], argv[2]);

    return EXIT_SUCCESS;
}