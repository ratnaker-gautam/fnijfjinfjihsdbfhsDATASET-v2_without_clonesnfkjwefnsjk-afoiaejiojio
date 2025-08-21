//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

typedef struct {
    char line[MAX_LENGTH];
} CodeLine;

void parseLine(const char *line, int lineNum) {
    const char *keywords[] = {
        "int", "return", "if", "else", "for", "while", "void", "include", "define"
    };
    int numKeywords = sizeof(keywords) / sizeof(keywords[0]);
    int foundKeyword = 0;

    // Tokenize the line
    char *token = strtok(line, " \t\n");
    while (token) {
        for (int i = 0; i < numKeywords; i++) {
            if (strcmp(token, keywords[i]) == 0) {
                foundKeyword = 1;
                printf("Line %d: Found keyword '%s'\n", lineNum, token);
            }
        }

        // Check for identifiers
        if (isalpha(token[0]) || token[0] == '_') {
            for (int j = 1; token[j] != '\0'; j++) {
                if (!isalnum(token[j]) && token[j] != '_') {
                    printf("Line %d: Invalid identifier '%s' found\n", lineNum, token);
                    break;
                }
            }
            if (!foundKeyword) {  // if identifier not a keyword
                printf("Line %d: Identifier '%s'\n", lineNum, token);
            }
        }

        // Check for numeric literals
        int isNumeric = 1;
        for (int j = 0; token[j] != '\0'; j++) {
            if (!isdigit(token[j])) {
                isNumeric = 0;
                break;
            }
        }
        if (isNumeric) {
            printf("Line %d: Numeric literal '%s'\n", lineNum, token);
        }

        token = strtok(NULL, " \t\n");
        foundKeyword = 0; // Reset keyword found flag
    }
}

void readCode(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    CodeLine codeLines[MAX_LINES];
    int lineCount = 0;

    while (lineCount < MAX_LINES && fgets(codeLines[lineCount].line, MAX_LENGTH, file)) {
        parseLine(codeLines[lineCount].line, lineCount + 1);
        lineCount++;
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    readCode(argv[1]);

    return EXIT_SUCCESS;
}