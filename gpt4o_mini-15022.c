//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 256
#define MAX_TOKENS 100

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_STRING,
    TOKEN_UNKNOWN,
    TOKEN_END
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_LENGTH];
} Token;

void print_token(Token token) {
    switch (token.type) {
        case TOKEN_KEYWORD:
            printf("Keyword: %s\n", token.value);
            break;
        case TOKEN_IDENTIFIER:
            printf("Identifier: %s\n", token.value);
            break;
        case TOKEN_NUMBER:
            printf("Number: %s\n", token.value);
            break;
        case TOKEN_OPERATOR:
            printf("Operator: %s\n", token.value);
            break;
        case TOKEN_STRING:
            printf("String: %s\n", token.value);
            break;
        default:
            printf("Unknown: %s\n", token.value);
    }
}

int is_keyword(const char *word) {
    const char *keywords[] = {
        "int", "return", "void", "if", "else", "while",
        "for", "break", "continue", "switch", "case", NULL
    };
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

Token get_token(char **input) {
    Token token;
    char *p = *input;

    while (isspace(*p)) p++;  // Skip whitespace

    if (*p == '\0') {
        token.type = TOKEN_END;
        strcpy(token.value, "EOF");
        *input = p;
        return token;
    }

    if (isalpha(*p) || *p == '_') {  // Identifier or Keyword
        char *start = p;
        while (isalnum(*p) || *p == '_') p++;
        size_t length = p - start;
        strncpy(token.value, start, length);
        token.value[length] = '\0';
        token.type = is_keyword(token.value) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
    } else if (isdigit(*p)) {  // Number
        char *start = p;
        while (isdigit(*p)) p++;
        size_t length = p - start;
        strncpy(token.value, start, length);
        token.value[length] = '\0';
        token.type = TOKEN_NUMBER;
    } else if (*p == '"') {  // String
        p++;  // Skip opening quote
        char *start = p;
        while (*p && *p != '"') p++;
        size_t length = p - start;
        strncpy(token.value, start, length);
        token.value[length] = '\0';
        if (*p == '"') p++;  // Skip closing quote
        token.type = TOKEN_STRING;
    } else {  // Operator or Unknown
        token.value[0] = *p;
        token.value[1] = '\0';
        token.type = TOKEN_OPERATOR;
        p++;
    }

    *input = p;
    return token;
}

void tokenize(const char *source) {
    char *input = strdup(source);
    Token token;
    
    printf("Tokens:\n");
    do {
        token = get_token(&input);
        print_token(token);
    } while (token.type != TOKEN_END);

    free(input);
}

int main() {
    const char *source_code = "int main() {\n"
                              "    int x = 10;\n"
                              "    if (x > 5) {\n"
                              "        return 1;\n"
                              "    } else {\n"
                              "        return 0;\n"
                              "    }\n"
                              "}\n";

    tokenize(source_code);
    return 0;
}