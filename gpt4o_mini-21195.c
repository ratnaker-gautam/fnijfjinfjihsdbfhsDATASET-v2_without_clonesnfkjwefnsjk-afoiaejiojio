//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LEN 256

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_SEMICOLON,
    TOKEN_UNKNOWN,
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_LEN];
} Token;

const char *keywords[] = { "int", "float", "char", "if", "else", "while", "return", NULL };

Token get_token(const char **src);
void parse(const char *src);
int is_keyword(const char *word);

int main(void) {
    const char *source_code = 
        "int main() {\n"
        "    int a = 5;\n"
        "    float b = 3.14;\n"
        "    if (a > b) {\n"
        "        return a;\n"
        "    } else {\n"
        "        return b;\n"
        "    }\n"
        "}";

    parse(source_code);
    
    return 0;
}

void parse(const char *src) {
    const char *p = src;
    Token token;
    
    while ((token = get_token(&p)).type != TOKEN_EOF) {
        switch (token.type) {
            case TOKEN_IDENTIFIER:
                printf("Identifier: %s\n", token.value);
                break;
            case TOKEN_NUMBER:
                printf("Number: %s\n", token.value);
                break;
            case TOKEN_OPERATOR:
                printf("Operator: %s\n", token.value);
                break;
            case TOKEN_KEYWORD:
                printf("Keyword: %s\n", token.value);
                break;
            case TOKEN_SEMICOLON:
                printf("Semicolon\n");
                break;
            case TOKEN_UNKNOWN:
                printf("Unknown Token: %s\n", token.value);
                break;
            default:
                break;
        }
    }
}

Token get_token(const char **src) {
    Token token;
    token.value[0] = '\0'; // Initialize the token value
    const char *s = *src;

    // Skip whitespace
    while (isspace(*s)) s++;

    // End of string
    if (*s == '\0') {
        token.type = TOKEN_EOF;
        return token;
    }

    // Identifiers and keywords
    if (isalpha(*s) || *s == '_') {
        char *start = (char *)s;
        while (isalnum(*s) || *s == '_') s++;
        size_t len = s - start;
        strncpy(token.value, start, len);
        token.value[len] = '\0';
        token.type = is_keyword(token.value) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
    }
    // Numbers
    else if (isdigit(*s) || (*s == '.' && isdigit(*(s + 1)))) {
        char *start = (char *)s;
        while (isdigit(*s) || *s == '.') s++;
        size_t len = s - start;
        strncpy(token.value, start, len);
        token.value[len] = '\0';
        token.type = TOKEN_NUMBER;
    }
    // Operators
    else if (strchr("+-*/=><", *s)) {
        token.value[0] = *s++;
        token.value[1] = '\0';
        token.type = TOKEN_OPERATOR;
    }
    // Semicolons
    else if (*s == ';') {
        s++;
        token.type = TOKEN_SEMICOLON;
    }
    // Unrecognized characters
    else {
        token.value[0] = *s++;
        token.value[1] = '\0';
        token.type = TOKEN_UNKNOWN;
    }

    *src = s; // Update source pointer
    return token;
}

int is_keyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(keywords[i], word) == 0) {
            return 1; // Found the keyword
        }
    }
    return 0; // Not a keyword
}