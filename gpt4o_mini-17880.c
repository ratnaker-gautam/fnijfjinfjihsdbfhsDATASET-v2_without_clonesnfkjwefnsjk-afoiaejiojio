//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TAG_NAME_LENGTH 50

int indentLevel = 0;

// Function to print indentation
void printIndentation(FILE *output) {
    for (int i = 0; i < indentLevel; i++) {
        fprintf(output, "    ");
    }
}

// Function to process and beautify the HTML
void beautifyHTML(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    int isWithinTag = 0;

    while (fgets(line, sizeof(line), input) != NULL) {
        char *ptr = line;
          
        // Clean leading whitespace
        while (isspace(*ptr)) ptr++;

        // Check opening tags
        if (strncmp(ptr, "<!DOCTYPE", 9) == 0) {
            printIndentation(output);
            fprintf(output, "%s", ptr);
            continue;
        }

        // Handle start tags
        if (*ptr == '<' && *(ptr + 1) != '/') {
            printIndentation(output);
            fprintf(output, "%s", ptr);
            indentLevel++;
            isWithinTag = 1;
            continue;
        }

        // Handle end tags
        if (*ptr == '<' && *(ptr + 1) == '/') {
            indentLevel--;
            printIndentation(output);
            fprintf(output, "%s", ptr);
            continue;
        }

        // Handle self-closing tags (like <br />)
        if (isWithinTag && strstr(ptr, "/>") != NULL) {
            printIndentation(output);
            fprintf(output, "%s", ptr);
            continue;
        }

        // Print lines within tags
        if (isWithinTag) {
            printIndentation(output);
            fprintf(output, "%s", ptr);
        }
    }
}

// Main function to handle input and output files
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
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

    printf("HTML beautification complete! Output saved to %s\n", argv[2]);

    return EXIT_SUCCESS;
}