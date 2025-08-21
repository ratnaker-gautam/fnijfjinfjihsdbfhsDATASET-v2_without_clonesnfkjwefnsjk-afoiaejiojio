//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CODE_LINES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char *lines[MAX_CODE_LINES];
    int line_count;
} CodeSnippet;

void init_code_snippet(CodeSnippet *snippet) {
    snippet->line_count = 0;
    for (int i = 0; i < MAX_CODE_LINES; i++) {
        snippet->lines[i] = (char *)malloc(MAX_LINE_LENGTH * sizeof(char));
    }
}

void free_code_snippet(CodeSnippet *snippet) {
    for (int i = 0; i < MAX_CODE_LINES; i++) {
        free(snippet->lines[i]);
    }
}

bool is_keyword(const char *word) {
    const char *keywords[] = {
        "int", "void", "return", "if", "else", "for", "while", "break", "continue", "switch", "case", NULL
    };
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool check_brackets(const char *code) {
    int balance = 0;
    for (const char *c = code; *c; c++) {
        if (*c == '{') balance++;
        else if (*c == '}') balance--;
        if (balance < 0) return false; // Unmatched closing bracket
    }
    return balance == 0; // True if balanced
}

bool check_semicolons(const CodeSnippet *snippet) {
    for (int i = 0; i < snippet->line_count; i++) {
        char *line = snippet->lines[i];
        if (strlen(line) > 0 && line[strlen(line) - 1] != ';' && !strstr(line, "if") && !strstr(line, "for") && !strstr(line, "while")) {
            return false; // Missing semicolon
        }
    }
    return true;
}

void parse_code_snippet(const CodeSnippet *snippet) {
    if (!check_semicolons(snippet)) {
        printf("Syntax Error: Missing semicolon on one or more lines.\n");
        return;
    }

    for (int i = 0; i < snippet->line_count; i++) {
        char *line = snippet->lines[i];
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            if (!is_keyword(token) && !(isdigit(token[0]) || token[0] == '_')) {
                printf("Syntax Warning: \"%s\" might be an unknown identifier at line %d.\n", token, i + 1);
            }
            token = strtok(NULL, " \t\n");
        }
    }

    // Check brackets after parsing keywords
    bool brackets_ok = true;
    for (int i = 0; i < snippet->line_count; i++) {
        brackets_ok &= check_brackets(snippet->lines[i]);
    }

    if (!brackets_ok) {
        printf("Syntax Error: Mismatched brackets found in the code.\n");
    } else {
        printf("Code is syntactically correct!\n");
    }
}

int main() {
    CodeSnippet snippet;
    init_code_snippet(&snippet);

    printf("Enter your C code snippet (end with CTRL+D or an empty line):\n");
    while (fgets(snippet.lines[snippet.line_count], MAX_LINE_LENGTH, stdin)) {
        if (strlen(snippet.lines[snippet.line_count]) == 1) break; // Empty line
        snippet.line_count++;
    }

    parse_code_snippet(&snippet);
    free_code_snippet(&snippet);

    return 0;
}