//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define LINE_LENGTH 256

typedef struct {
    char lines[MAX_LINES][LINE_LENGTH];
    int count;
} CodeBlock;

void addLine(CodeBlock *block, const char *line) {
    if (block->count < MAX_LINES) {
        strncpy(block->lines[block->count], line, LINE_LENGTH);
        block->lines[block->count][LINE_LENGTH - 1] = '\0'; // Ensure null termination
        block->count++;
    } else {
        fprintf(stderr, "CodeBlock is full, cannot add more lines.\n");
    }
}

int isKeyword(const char *word) {
    const char *keywords[] = {
        "int", "float", "double", "char", "return", "if", "else", "while", "for", "break", 
        "continue", "void", "struct", "union", "typedef", "static", "extern", "const", 
        "volatile", "sizeof", "switch", "case", "default", "goto"
    };
    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void parseCode(const CodeBlock *block) {
    for (int i = 0; i < block->count; i++) {
        char buffer[LINE_LENGTH];
        strcpy(buffer, block->lines[i]);
        char *token = strtok(buffer, " \t\n");
        
        while (token != NULL) {
            if (isKeyword(token)) {
                printf("Keyword found: '%s' in line %d\n", token, i + 1);
            } else {
                printf("Identifier/Other found: '%s' in line %d\n", token, i + 1);
            }
            token = strtok(NULL, " \t\n");
        }
    }
}

void printCodeBlock(const CodeBlock *block) {
    printf("Code Block:\n");
    for (int i = 0; i < block->count; i++) {
        printf("%d: %s\n", i + 1, block->lines[i]);
    }
}

int main() {
    CodeBlock codeBlock;
    codeBlock.count = 0;

    // Adding hypothetical C code lines
    addLine(&codeBlock, "int main() {");
    addLine(&codeBlock, "    float a = 5.0;");
    addLine(&codeBlock, "    if (a > 0) {");
    addLine(&codeBlock, "        return 1;");
    addLine(&codeBlock, "    } else {");
    addLine(&codeBlock, "        return 0;");
    addLine(&codeBlock, "    }");
    addLine(&codeBlock, "}");

    // Print and parse the code block
    printCodeBlock(&codeBlock);
    parseCode(&codeBlock);

    return 0;
}