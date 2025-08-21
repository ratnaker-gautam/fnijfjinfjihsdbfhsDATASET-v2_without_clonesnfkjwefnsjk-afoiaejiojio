//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_LEN 256

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SYMBOL,
    TOKEN_STRING,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_LEN];
} Token;

const char *keywords[] = {
    "int", "float", "double", "char", "void", "return", "if", "else", "for", 
    "while", "break", "continue", "switch", "case", "default", "include", "define",
    NULL
};

int is_keyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType get_token_type(const char *token) {
    if (isdigit(token[0])) {
        return TOKEN_NUMBER;
    }
    if (token[0] == '"') {
        return TOKEN_STRING;
    }
    if (is_keyword(token)) {
        return TOKEN_KEYWORD;
    }
    if (isalpha(token[0]) || token[0] == '_') {
        return TOKEN_IDENTIFIER;
    }
    if (strchr("+-*/=<>!&|;", token[0])) {
        return TOKEN_OPERATOR;
    }
    return TOKEN_UNKNOWN;
}

void tokenize(const char *input, Token *tokens, int *token_count) {
    char current_token[MAX_LEN];
    int pos = 0;
    
    for (int i = 0; 1; i++) {
        char c = input[i];
        if (isspace(c) || c == '\0') {
            if (pos > 0) {
                current_token[pos] = '\0';
                tokens[*token_count].type = get_token_type(current_token);
                strncpy(tokens[*token_count].value, current_token, MAX_LEN);
                (*token_count)++;
                pos = 0;
                if (c == '\0') break;
            }
        } else {
            current_token[pos++] = c;
        }
    }
}

void print_tokens(Token *tokens, int token_count) {
    for (int i = 0; i < token_count; i++) {
        printf("Token: %-10s Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_KEYWORD: printf("KEYWORD\n"); break;
            case TOKEN_IDENTIFIER: printf("IDENTIFIER\n"); break;
            case TOKEN_NUMBER: printf("NUMBER\n"); break;
            case TOKEN_OPERATOR: printf("OPERATOR\n"); break;
            case TOKEN_STRING: printf("STRING\n"); break;
            case TOKEN_UNKNOWN: printf("UNKNOWN\n"); break;
            default: printf("UNKNOWN\n");
        }
    }
}

int main() {
    const char *input = 
        "#include <stdio.h>\n"
        "int main() {\n"
        "    int a = 5;\n"
        "    float b = a + 2.5;\n"
        "    if (b > a) {\n"
        "        printf(\"%f is greater than %d\\n\", b, a);\n"
        "    }\n"
        "    return 0;\n"
        "}\n";

    Token tokens[MAX_TOKENS];
    int token_count = 0;

    tokenize(input, tokens, &token_count);
    print_tokens(tokens, token_count);

    return 0;
}