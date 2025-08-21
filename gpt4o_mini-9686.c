//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LENGTH 256

// Enumeration for token types
typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SEPARATOR,
    TOKEN_UNKNOWN,
    TOKEN_EOF
} TokenType;

// Structure to hold tokens
typedef struct {
    TokenType type;
    char value[MAX_LENGTH];
} Token;

// Function prototypes
void initialize_tokens();
Token get_next_token(char *line, int *pos);
void parse_line(char *line);
void print_token(Token token);
void print_usage(const char *program_name);

const char *keywords[] = {
    "int", "float", "char", "if", "else", "while", "for", "return", "void", "include"
};

const int num_keywords = sizeof(keywords) / sizeof(keywords[0]);

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char line[MAX_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        printf("Parsing line: %s", line);
        parse_line(line);
    }

    fclose(file);
    return EXIT_SUCCESS;
}

// Function to print usage
void print_usage(const char *program_name) {
    printf("Usage: %s <source_file.c>\n", program_name);
}

// Function to parse a line of code
void parse_line(char *line) {
    int pos = 0;
    Token token;

    while (line[pos] != '\0') {
        token = get_next_token(line, &pos);
        if (token.type != TOKEN_EOF && token.type != TOKEN_UNKNOWN) {
            print_token(token);
        }
    }
}

// Function to get the next token from the line
Token get_next_token(char *line, int *pos) {
    Token token;
    token.type = TOKEN_UNKNOWN;
    token.value[0] = '\0';

    // Skip whitespace
    while (line[*pos] == ' ' || line[*pos] == '\t') {
        (*pos)++;
    }

    // End of line
    if (line[*pos] == '\0' || line[*pos] == '\n') {
        token.type = TOKEN_EOF;
        return token;
    }

    // Handle keywords and identifiers
    if ((line[*pos] >= 'a' && line[*pos] <= 'z') || 
        (line[*pos] >= 'A' && line[*pos] <= 'Z') || 
        line[*pos] == '_') {
        
        int start = *pos;
        while ((line[*pos] >= 'a' && line[*pos] <= 'z') || 
               (line[*pos] >= 'A' && line[*pos] <= 'Z') || 
               (line[*pos] >= '0' && line[*pos] <= '9') || 
               line[*pos] == '_') {
            (*pos)++;
        }

        strncpy(token.value, &line[start], *pos - start);
        token.value[*pos - start] = '\0';

        // Check if it's a keyword
        for (int i = 0; i < num_keywords; i++) {
            if (strcmp(token.value, keywords[i]) == 0) {
                token.type = TOKEN_KEYWORD;
                return token;
            }
        }

        token.type = TOKEN_IDENTIFIER;
        return token;
    }

    // Handle numbers
    if (line[*pos] >= '0' && line[*pos] <= '9') {
        int start = *pos;
        while (line[*pos] >= '0' && line[*pos] <= '9') {
            (*pos)++;
        }

        strncpy(token.value, &line[start], *pos - start);
        token.value[*pos - start] = '\0';
        token.type = TOKEN_NUMBER;
        return token;
    }

    // Handle operators
    if (strchr("+-*/%=", line[*pos])) {
        token.value[0] = line[*pos];
        token.value[1] = '\0';
        token.type = TOKEN_OPERATOR;
        (*pos)++;
        return token;
    }

    // Handle separators
    if (strchr("();,{}", line[*pos])) {
        token.value[0] = line[*pos];
        token.value[1] = '\0';
        token.type = TOKEN_SEPARATOR;
        (*pos)++;
        return token;
    }

    // If no token recognized
    (*pos)++;
    return token;
}

// Function to print a token
void print_token(Token token) {
    const char *type_names[] = {
        "KEYWORD",
        "IDENTIFIER",
        "NUMBER",
        "OPERATOR",
        "SEPARATOR",
        "UNKNOWN",
        "EOF"
    };
    printf("Token Type: %-10s | Value: \"%s\"\n", type_names[token.type], token.value);
}