//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

typedef struct {
    char lines[MAX_LINES][MAX_LENGTH];
    int count;
} CodeBlock;

void addLine(CodeBlock *codeBlock, const char *line) {
    if (codeBlock->count < MAX_LINES) {
        strncpy(codeBlock->lines[codeBlock->count], line, MAX_LENGTH - 1);
        codeBlock->lines[codeBlock->count][MAX_LENGTH - 1] = '\0'; // Ensure null termination
        codeBlock->count++;
    }
}

void displayCodeBlock(const CodeBlock *codeBlock) {
    printf("Parsed Code Block:\n");
    for (int i = 0; i < codeBlock->count; i++) {
        printf("%s\n", codeBlock->lines[i]);
    }
}

int isStartOfFunction(const char *line) {
    return (strstr(line, "int ") || strstr(line, "void ") || strstr(line, "char ") ||
            strstr(line, "float ") || strstr(line, "double "));
}

void parseCode(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return;
    }

    CodeBlock codeBlock;
    codeBlock.count = 0;
    char currentLine[MAX_LENGTH];

    while (fgets(currentLine, sizeof(currentLine), file)) {
        if (isStartOfFunction(currentLine)) {
            addLine(&codeBlock, currentLine);
            while (fgets(currentLine, sizeof(currentLine), file)) {
                addLine(&codeBlock, currentLine);
                if (strchr(currentLine, '}')) {
                    break; // End of function
                }
            }
        }
    }

    fclose(file);
    displayCodeBlock(&codeBlock);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parseCode(argv[1]);

    return EXIT_SUCCESS;
}