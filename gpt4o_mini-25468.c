//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 64
#define MAX_NUM_TOKENS 100

typedef enum {
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_LITERAL,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_PUNCTUATOR,
    TOKEN_TYPE_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char* keywords[] = {
    "if", "else", "while", "for", "return", "int", "float", "char", "void", "break", "continue"
};

int is_keyword(const char* word) {
    for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1; // Found keyword
        }
    }
    return 0; // Not a keyword
}

TokenType identify_token_type(const char* token) {
    // Check if it's a keyword
    if (is_keyword(token)) {
        return TOKEN_TYPE_KEYWORD;
    }
    
    // Check if it's an identifier or literal
    if (isalpha(token[0]) || token[0] == '_') {
        return TOKEN_TYPE_IDENTIFIER;
    } else if (isdigit(token[0])) {
        return TOKEN_TYPE_LITERAL;
    }
    
    // Check for operators
    if (strchr("+-*/%=&|!<>", token[0]) != NULL) {
        return TOKEN_TYPE_OPERATOR;
    }
    
    // Check for punctuators
    if (strchr(",;(){}", token[0]) != NULL) {
        return TOKEN_TYPE_PUNCTUATOR;
    }
    
    return TOKEN_TYPE_UNKNOWN;
}

void tokenize(const char* source_code, Token tokens[], int* token_count) {
    const char* delimiters = " \n\t(){}[],;+-*/%=&|!<> ";
    char* copy_code = strdup(source_code);
    char* token_str = strtok(copy_code, delimiters);
    
    while (token_str != NULL) {
        Token current_token;
        strncpy(current_token.value, token_str, MAX_TOKEN_LENGTH);
        current_token.value[MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null-termination
        current_token.type = identify_token_type(token_str);
        
        tokens[(*token_count)++] = current_token;
        token_str = strtok(NULL, delimiters);
    }
    
    free(copy_code);
}

void print_tokens(const Token tokens[], int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Value: %-15s Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_TYPE_KEYWORD:     printf("Keyword\n"); break;
            case TOKEN_TYPE_IDENTIFIER:   printf("Identifier\n"); break;
            case TOKEN_TYPE_LITERAL:      printf("Literal\n"); break;
            case TOKEN_TYPE_OPERATOR:     printf("Operator\n"); break;
            case TOKEN_TYPE_PUNCTUATOR:   printf("Punctuator\n"); break;
            default:                     printf("Unknown\n"); break;
        }
    }
}

int main() {
    const char* source_code = 
        "int main() {\n"
        "    int a = 5;\n"
        "    float b = 3.14;\n"
        "    if (a > b) {\n"
        "        return a;\n"
        "    } else {\n"
        "        return b;\n"
        "    }\n"
        "}\n";

    Token tokens[MAX_NUM_TOKENS];
    int token_count = 0;

    tokenize(source_code, tokens, &token_count);
    print_tokens(tokens, token_count);

    return 0;
}