//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

typedef struct {
    char lineContent[MAX_LENGTH];
    int lineNumber;
} CodeLine;

void parseAndPrintLines(CodeLine *codeLines, int lineCount) {
    printf("Parsed C Code:\n");
    for (int i = 0; i < lineCount; i++) {
        printf("Line %d: %s", codeLines[i].lineNumber, codeLines[i].lineContent);
    }
}

int isCommentLine(const char *line) {
    return line[0] == '/' && line[1] == '/';
}

int isEmptyLine(const char *line) {
    return strlen(line) == 0 || (line[0] == '\n');
}

void parseCode(FILE *file) {
    CodeLine codeLines[MAX_LINES];
    char buffer[MAX_LENGTH];
    int lineCount = 0;

    while (fgets(buffer, sizeof(buffer), file) && lineCount < MAX_LINES) {
        if (!isCommentLine(buffer) && !isEmptyLine(buffer)) {
            strcpy(codeLines[lineCount].lineContent, buffer);
            codeLines[lineCount].lineNumber = lineCount + 1;
            lineCount++;
        }
    }

    parseAndPrintLines(codeLines, lineCount);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    parseCode(file);
    fclose(file);

    return 0;
}