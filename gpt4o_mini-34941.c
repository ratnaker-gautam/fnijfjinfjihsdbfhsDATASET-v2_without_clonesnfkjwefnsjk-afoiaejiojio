//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKENS 64
#define MAX_TOKEN_LENGTH 32

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH];
    int token_count;
} Line;

// Function to parse a line into tokens
Line parse_line(const char *line) {
    Line parsed_line;
    parsed_line.token_count = 0;

    char *token = strtok((char *)line, " \t\n");
    while (token != NULL && parsed_line.token_count < MAX_TOKENS) {
        strncpy(parsed_line.tokens[parsed_line.token_count++], token, MAX_TOKEN_LENGTH);
        token = strtok(NULL, " \t\n");
    }

    return parsed_line;
}

// Function to check if a character is a C language keyword
int is_keyword(const char *token) {
    const char *keywords[] = {
        "auto", "break", "case", "char", "const", "continue",
        "default", "do", "double", "else", "enum", "extern",
        "float", "for", "goto", "if", "int", "long", "register",
        "return", "short", "signed", "sizeof", "static", "struct",
        "switch", "typedef", "union", "unsigned", "void", "volatile",
        "while"
    };
    
    for (int i = 0; i < sizeof(keywords)/sizeof(keywords[0]); i++) {
        if (strcmp(keywords[i], token) == 0) {
            return 1; // is a keyword
        }
    }
    return 0; // not a keyword
}

// Function to identify the type of token
const char* identify_token(const char* token) {
    if (is_keyword(token)) {
        return "Keyword";
    }
    
    if (strchr(token, '(') || strchr(token, ')')) {
        return "Parenthesis";
    }
    
    if (strchr(token, '{') || strchr(token, '}')) {
        return "Brace";
    }
    
    if (strchr(token, ';')) {
        return "Semicolon";
    }

    if (strchr(token, '=')) {
        return "Assignment Operator";
    }

    // Check for identifiers (variables, functions)
    if (isalpha(token[0]) || token[0] == '_') {
        for (int i = 1; token[i] != '\0'; i++) {
            if (!isalnum(token[i]) && token[i] != '_') {
                return "Invalid Identifier";
            }
        }
        return "Identifier";
    }

    // Check for constants (numbers)
    int is_number = 1;
    for (int i = 0; token[i] != '\0'; i++) {
        if (!isdigit(token[i])) {
            is_number = 0;
            break;
        }
    }
    
    return is_number ? "Constant" : "Unknown";
}

// Function to print the tokens and their types
void print_tokens(const Line *line) {
    printf("Tokens and their types:\n");
    for (int i = 0; i < line->token_count; i++) {
        printf("Token: %-15s Type: %s\n", line->tokens[i], identify_token(line->tokens[i]));
    }
}

int main() {
    char line[MAX_LINE_LENGTH];

    printf("Enter lines of C code (type 'exit' to finish):\n");

    while (1) {
        // Read line from standard input
        if (!fgets(line, sizeof(line), stdin)) {
            break; // End of file or error
        }

        // Exit if user types 'exit'
        if (strcmp(line, "exit\n") == 0) {
            break;
        }

        // Parse the line into tokens
        Line parsed_line = parse_line(line);

        // Print the tokens and their types
        print_tokens(&parsed_line);
    }

    return 0;
}