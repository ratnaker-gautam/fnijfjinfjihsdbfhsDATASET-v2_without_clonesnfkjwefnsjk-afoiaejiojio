//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_TOKENS 100

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_OPERATOR,
    TOKEN_LITERAL,
    TOKEN_SYMBOL,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int count;
} TokenList;

const char *keywords[] = {
    "int", "float", "char", "double", "if", "else", "for", "while", "return", "void", NULL
};

// Function prototypes
void init_token_list(TokenList *list);
void add_token(TokenList *list, const char *value, TokenType type);
void print_tokens(const TokenList *list);
TokenType identify_token(const char *value);
void parse_code(const char *code);
void tokenize(const char *code, TokenList *list);
void free_tokens(TokenList *list);

int main() {
    const char *code = 
        "int main() {\n"
        "    int a = 5;\n"
        "    float b = 3.14;\n"
        "    if (a > b) {\n"
        "        return 1;\n"
        "    } else {\n"
        "        return 0;\n"
        "    }\n"
        "}\n";

    printf("Parsing the following C code:\n%s", code);
    parse_code(code);
    
    return 0;
}

void parse_code(const char *code) {
    TokenList list;
    init_token_list(&list);
    tokenize(code, &list);
    print_tokens(&list);
    free_tokens(&list);
}

void init_token_list(TokenList *list) {
    list->count = 0;
}

void add_token(TokenList *list, const char *value, TokenType type) {
    if (list->count < MAX_TOKENS) {
        strncpy(list->tokens[list->count].value, value, MAX_TOKEN_LENGTH);
        list->tokens[list->count].value[MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null-termination
        list->tokens[list->count].type = type;
        list->count++;
    } else {
        fprintf(stderr, "Warning: Token list is full!\n");
    }
}

TokenType identify_token(const char *value) {
    // Check for keywords
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(value, keywords[i]) == 0) {
            return TOKEN_KEYWORD;
        }
    }
    
    // Check for literals (basic check for literals)
    if (value[0] >= '0' && value[0] <= '9') {
        return TOKEN_LITERAL;
    }

    // Check for identifiers (simplistic check)
    if ((value[0] >= 'a' && value[0] <= 'z') || (value[0] >= 'A' && value[0] <= 'Z')) {
        return TOKEN_IDENTIFIER;
    }

    // Check for operators and symbols
    if (strchr("+-*/%(){}", value[0]) != NULL) {
        return TOKEN_SYMBOL;
    }

    return TOKEN_UNKNOWN;
}

void tokenize(const char *code, TokenList *list) {
    char token[MAX_TOKEN_LENGTH];
    int index = 0;

    for (const char *ptr = code; *ptr != '\0'; ptr++) {
        if (isalnum(*ptr) || *ptr == '_') { // Building token for identifiers/literals
            token[index++] = *ptr;
        } else {
            if (index > 0) { // End of a token
                token[index] = '\0';
                TokenType type = identify_token(token);
                add_token(list, token, type);
                index = 0; // Reset index for the next token
            }
            if (!isspace(*ptr)) { // Check for non-whitespace characters
                token[0] = *ptr; // Single character tokens (operators, symbols)
                token[1] = '\0';
                TokenType type = identify_token(token);
                add_token(list, token, type);
            }
        }
    }

    if (index > 0) { // If there is a token left at the end
        token[index] = '\0';
        TokenType type = identify_token(token);
        add_token(list, token, type);
    }
}

void print_tokens(const TokenList *list) {
    printf("\nParsed Tokens:\n");
    for (int i = 0; i < list->count; i++) {
        const char *type_str;
        switch (list->tokens[i].type) {
            case TOKEN_KEYWORD: type_str = "Keyword"; break;
            case TOKEN_IDENTIFIER: type_str = "Identifier"; break;
            case TOKEN_OPERATOR: type_str = "Operator"; break;
            case TOKEN_LITERAL: type_str = "Literal"; break;
            case TOKEN_SYMBOL: type_str = "Symbol"; break;
            default: type_str = "Unknown"; break;
        }
        printf("Token: %-20s Type: %s\n", list->tokens[i].value, type_str);
    }
}

void free_tokens(TokenList *list) {
    // In this simple implementation, we don't allocate additional memory, so we don't need special handling.
    // This function is included to demonstrate scalability for future changes.
}