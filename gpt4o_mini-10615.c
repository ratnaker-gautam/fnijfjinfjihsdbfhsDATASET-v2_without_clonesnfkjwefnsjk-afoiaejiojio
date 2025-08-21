//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

typedef struct {
    char lines[MAX_LINES][MAX_LENGTH];
    int lineCount;
} CodeSnippet;

void initialize(CodeSnippet* snippet) {
    snippet->lineCount = 0;
}

void addLine(CodeSnippet* snippet, const char* line) {
    if (snippet->lineCount < MAX_LINES) {
        strncpy(snippet->lines[snippet->lineCount], line, MAX_LENGTH);
        snippet->lines[snippet->lineCount][MAX_LENGTH - 1] = '\0'; // Ensure null termination
        snippet->lineCount++;
    } else {
        printf("Error: Maximum line count reached.\n");
    }
}

void printSnippet(const CodeSnippet* snippet) {
    for (int i = 0; i < snippet->lineCount; i++) {
        printf("%s\n", snippet->lines[i]);
    }
}

int parseCCode(const char* codeLine) {
    const char* keywords[] = {
        "int", "float", "double", "char", "if", "else", "for", "while", "return", 
        "void", "struct", "typedef", "include", "define"
    };
    
    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strstr(codeLine, keywords[i]) != NULL) {
            printf("Keyword found: %s in line: %s\n", keywords[i], codeLine);
            return 1; // Indicate that a keyword was found
        }
    }
    return 0; // No keywords found
}

void parseSnippet(CodeSnippet* snippet) {
    printf("Parsing Code Snippet:\n\n");
    for (int i = 0; i < snippet->lineCount; i++) {
        if (!parseCCode(snippet->lines[i])) {
            printf("No keywords in line: %s\n", snippet->lines[i]);
        }
    }
}

int main() {
    CodeSnippet mySnippet;
    initialize(&mySnippet);

    printf("Enter C code lines (type 'END' to finish):\n");
    char buffer[MAX_LENGTH];
    
    while (1) {
        fgets(buffer, MAX_LENGTH, stdin);
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character

        if (strcmp(buffer, "END") == 0) {
            break;
        }

        addLine(&mySnippet, buffer);
    }

    printf("\nYour C Code Snippet:\n");
    printSnippet(&mySnippet);
    parseSnippet(&mySnippet);

    return 0;
}