//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Token {
    char type[20];
    char value[100];
} Token;

void identify_token(const char *input, Token *token) {
    if (isdigit(*input)) {
        strcpy(token->type, "NUMBER");
        strcpy(token->value, input);
        while (isdigit(*input)) input++;
    } else if (isalpha(*input)) {
        strcpy(token->type, "IDENTIFIER");
        strcpy(token->value, input);
        while (isalnum(*input)) input++;
    } else {
        strcpy(token->type, "SYMBOL");
        strncpy(token->value, input, 1);
        token->value[1] = '\0';
        input++;
    }
}

void parse(const char *code) {
    Token token;
    const char *current = code;

    while (*current) {
        while (isspace(*current)) current++; // Skip whitespace

        if (*current == '\0') break; // End of input

        identify_token(current, &token);
        
        // Print the token
        printf("Token: Type: %-12s Value: \"%s\"\n", token.type, token.value);
        
        // Move the current position in code
        if (strcmp(token.type, "NUMBER") == 0) {
            while (isdigit(*current)) current++;
        } else if (strcmp(token.type, "IDENTIFIER") == 0) {
            while (isalnum(*current)) current++;
        } else {
            current++; // Move past symbol
        }
    }
}

void shape_shift_code(const char *code) {
    printf("Parsing the following C Syntax code:\n\"%s\"\n\n", code);
    parse(code);
}

int main() {
    const char *code_snippet = 
        "int main() { \n"
        "    int a = 10; \n"
        "    float b = 20.5; \n"
        "    char c = 'A'; \n"
        "    if (a > 5) { \n"
        "        printf(\"Hello World\\n\"); \n"
        "    } \n"
        "    return 0; \n"
        "}";

    shape_shift_code(code_snippet);

    return 0;
}