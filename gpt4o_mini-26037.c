//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

typedef struct {
    char line[MAX_LENGTH];
} CodeLine;

typedef struct {
    CodeLine lines[MAX_LINES];
    int count;
} CodeBlock;

void initializeCodeBlock(CodeBlock *codeBlock) {
    codeBlock->count = 0;
}

void addLine(CodeBlock *codeBlock, const char *line) {
    if (codeBlock->count < MAX_LINES) {
        strncpy(codeBlock->lines[codeBlock->count].line, line, MAX_LENGTH);
        codeBlock->count++;
    } else {
        fprintf(stderr, "Code block is full! Cannot add more lines.\n");
    }
}

void printCodeBlock(const CodeBlock *codeBlock) {
    for (int i = 0; i < codeBlock->count; i++) {
        printf("%s\n", codeBlock->lines[i].line);
    }
}

int checkSyntax(const char *line) {
    // Very simplified syntax check
    if (strchr(line, '{') && strchr(line, '}')) {
        return 1; // Syntax correct
    }
    return 0; // Syntax error
}

void parseCodeBlock(const CodeBlock *codeBlock) {
    for (int i = 0; i < codeBlock->count; i++) {
        const char *line = codeBlock->lines[i].line;
        if (checkSyntax(line) == 0) {
            fprintf(stderr, "Syntax error in line %d: %s\n", i + 1, line);
        }
    }
}

void interactiveCodeInput(CodeBlock *codeBlock) {
    char buffer[MAX_LENGTH];

    printf("Enter your C code (type 'END' to finish):\n");
    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character

        if (strcmp(buffer, "END") == 0) {
            break;
        }

        addLine(codeBlock, buffer);
    }
}

int main(void) {
    CodeBlock myCodeBlock;
    initializeCodeBlock(&myCodeBlock);
    
    interactiveCodeInput(&myCodeBlock);
    
    printf("\nYou entered the following code:\n");
    printCodeBlock(&myCodeBlock);
    
    printf("\nParsing the code for syntax...\n");
    parseCodeBlock(&myCodeBlock);

    return 0;
}