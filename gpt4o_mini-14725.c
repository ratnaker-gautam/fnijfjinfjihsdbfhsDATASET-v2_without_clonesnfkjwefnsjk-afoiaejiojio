//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define MAX_TOKENS 128

// Token Types
enum TokenType {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATION,
    TOKEN_UNKNOWN
};

// Token Structure
typedef struct {
    char value[MAX_LENGTH];
    enum TokenType type;
} Token;

// Function Prototypes
void tokenize(const char *source, Token *tokens, int *token_count);
void print_tokens(Token *tokens, int token_count);
int is_operator(char c);
int is_punctuation(char c);

// Main Function
int main() {
    char source[MAX_LENGTH];
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    printf("Enter a C code snippet (end with a period):\n");
    fgets(source, MAX_LENGTH, stdin);
    source[strcspn(source, ".")] = 0; // Replace period with null terminator

    tokenize(source, tokens, &token_count);
    print_tokens(tokens, token_count);

    return 0;
}

// Tokenizing Function
void tokenize(const char *source, Token *tokens, int *token_count) {
    const char *ptr = source;
    while (*ptr) {
        // Skipping whitespace
        if (isspace(*ptr)) {
            ptr++;
            continue;
        }

        if (isalpha(*ptr)) { // Identifier or keyword
            char ident[MAX_LENGTH];
            int len = 0;
            while (isalnum(*ptr) || *ptr == '_') {
                ident[len++] = *ptr++;
            }
            ident[len] = '\0';
            strncpy(tokens[*token_count].value, ident, MAX_LENGTH);
            tokens[*token_count].type = TOKEN_IDENTIFIER;
            (*token_count)++;
        } else if (isdigit(*ptr)) { // Number
            char number[MAX_LENGTH];
            int len = 0;
            while (isdigit(*ptr)) {
                number[len++] = *ptr++;
            }
            number[len] = '\0';
            strncpy(tokens[*token_count].value, number, MAX_LENGTH);
            tokens[*token_count].type = TOKEN_NUMBER;
            (*token_count)++;
        } else if (is_operator(*ptr)) { // Operator
            tokens[*token_count].value[0] = *ptr;
            tokens[*token_count].value[1] = '\0';
            tokens[*token_count].type = TOKEN_OPERATOR;
            (*token_count)++;
            ptr++;
        } else if (is_punctuation(*ptr)) { // Punctuation
            tokens[*token_count].value[0] = *ptr;
            tokens[*token_count].value[1] = '\0';
            tokens[*token_count].type = TOKEN_PUNCTUATION;
            (*token_count)++;
            ptr++;
        } else { // Unknown
            tokens[*token_count].value[0] = *ptr;
            tokens[*token_count].value[1] = '\0';
            tokens[*token_count].type = TOKEN_UNKNOWN;
            (*token_count)++;
            ptr++;
        }
    }
}

// Function to print tokens
void print_tokens(Token *tokens, int token_count) {
    printf("\nTokenized Output:\n");
    for (int i = 0; i < token_count; i++) {
        const char *type_strings[] = {
            "Identifier",
            "Number",
            "Operator",
            "Punctuation",
            "Unknown"
        };
        printf("Token: %-15s Type: %s\n", tokens[i].value, type_strings[tokens[i].type]);
    }
}

// Function to check if a character is an operator
int is_operator(char c) {
    return strchr("+-*/=%&|^!<>", c) != NULL;
}

// Function to check if a character is punctuation
int is_punctuation(char c) {
    return strchr(";(),{}[]", c) != NULL;
}