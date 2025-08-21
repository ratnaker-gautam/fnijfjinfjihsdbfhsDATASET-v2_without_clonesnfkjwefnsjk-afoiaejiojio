//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 10

void printIndents(int level) {
    for (int i = 0; i < level; i++) {
        printf("    "); // Four spaces for each indent
    }
}

void beautifyHtml(const char *inputFile, const char *outputFile) {
    FILE *input, *output;
    char line[MAX_LINE_LENGTH];
    int indentLevel = 0;

    input = fopen(inputFile, "r");
    if (input == NULL) {
        printf("Hey! Couldn't open the input file :(\n");
        return;
    }

    output = fopen(outputFile, "w");
    if (output == NULL) {
        printf("Oops! Couldn't create the output file.\n");
        fclose(input);
        return;
    }

    printf("✨ Starting the beautification process! ✨\n");

    while (fgets(line, sizeof(line), input)) {
        char *token = strtok(line, "<>\n");
        while (token != NULL) {
            // Handle opening tags
            if (strchr(token, '/') == NULL) {
                if (strlen(token) > 0) {
                    printIndents(indentLevel);
                    fprintf(output, "<%s>\n", token);
                    indentLevel++;
                }
            } else { // Handle closing tags
                indentLevel--;
                if (strlen(token) > 0) {
                    printIndents(indentLevel);
                    fprintf(output, "</%s>\n", token);
                }
            }
            token = strtok(NULL, "<>\n");
        }
    }

    printf("🎉 Beautification complete! Your beautiful HTML is ready! 🎉\n");

    fclose(input);
    fclose(output);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <inputfile.html> <outputfile.html>\n", argv[0]);
        return 1;
    }

    beautifyHtml(argv[1], argv[2]);
    return 0;
}