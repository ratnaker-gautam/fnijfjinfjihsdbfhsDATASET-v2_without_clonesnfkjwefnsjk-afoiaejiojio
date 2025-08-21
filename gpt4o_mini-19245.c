//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 512
#define MAX_TOKEN_LENGTH 32
#define MAX_TOKENS 128

typedef enum {
    TOKEN_INVALID,
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_STRING,
    TOKEN_PUNCTUATION,
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

const char *keywords[] = {
    "if", "else", "for", "while", "return", "int", "float", "char", "void", "printf", NULL
};

// Function prototypes
void initToken(Token *token, TokenType type, const char *value);
int isKeyword(const char *token);
void tokenizeLine(const char *line, Token *tokens, int *tokenCount);
void printTokens(Token *tokens, int tokenCount);
void freeTokens(Token *tokens);

int main() {
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int tokenCount = 0;

    printf("C Syntax Tokenizer\n");
    printf("-------------------\n");

    while (1) {
        printf("Enter a line of C code (or type 'exit' to quit): ");
        if (!fgets(line, sizeof(line), stdin)) {
            break; // Handle EOF
        }

        // Remove the newline character at the end
        line[strcspn(line, "\n")] = 0;

        // Exit condition
        if (strcmp(line, "exit") == 0) {
            break;
        }

        tokenCount = 0;
        tokenizeLine(line, tokens, &tokenCount);
        printTokens(tokens, tokenCount);
        freeTokens(tokens);
    }

    printf("Exiting C Syntax Tokenizer.\n");
    return 0;
}

void initToken(Token *token, TokenType type, const char *value) {
    token->type = type;
    strncpy(token->value, value, MAX_TOKEN_LENGTH - 1);
    token->value[MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null-termination
}

int isKeyword(const char *token) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1; // Found a keyword
        }
    }
    return 0; // Not a keyword
}

void tokenizeLine(const char *line, Token *tokens, int *tokenCount) {
    const char *ptr = line;
    char tokenValue[MAX_TOKEN_LENGTH];
    int index = 0;

    while (*ptr) {
        while (isspace(*ptr)) ptr++; // Skip whitespaces

        if (isalpha(*ptr) || *ptr == '_') { // Identify identifiers and keywords
            index = 0;
            while (isalnum(*ptr) || *ptr == '_') {
                tokenValue[index++] = *ptr++;
            }
            tokenValue[index] = '\0';

            TokenType type = isKeyword(tokenValue) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
            initToken(&tokens[(*tokenCount)++], type, tokenValue);
        } else if (isdigit(*ptr)) { // Identify numbers
            index = 0;
            while (isdigit(*ptr)) {
                tokenValue[index++] = *ptr++;
            }
            tokenValue[index] = '\0';
            initToken(&tokens[(*tokenCount)++], TOKEN_NUMBER, tokenValue);
        } else if (*ptr == '\"') { // Identify string literals
            index = 0;
            tokenValue[index++] = *ptr++; // Skip the opening quote
            while (*ptr && *ptr != '\"') {
                tokenValue[index++] = *ptr++;
            }
            if (*ptr == '\"') {
                tokenValue[index++] = *ptr++; // Skip the closing quote
            }
            tokenValue[index] = '\0';
            initToken(&tokens[(*tokenCount)++], TOKEN_STRING, tokenValue);
        } else if (strchr("+-*/%=&|<>!;", *ptr)) { // Identify operators
            tokenValue[0] = *ptr++;
            tokenValue[1] = '\0';
            initToken(&tokens[(*tokenCount)++], TOKEN_OPERATOR, tokenValue);
        } else if (strchr("(){}[];,", *ptr)) { // Identify punctuation
            tokenValue[0] = *ptr++;
            tokenValue[1] = '\0';
            initToken(&tokens[(*tokenCount)++], TOKEN_PUNCTUATION, tokenValue);
        } else {
            // Skip invalid characters
            ptr++;
        }
    }

    initToken(&tokens[(*tokenCount)++], TOKEN_EOF, "EOF");
}

void printTokens(Token *tokens, int tokenCount) {
    printf("\nTokens:\n");
    for (int i = 0; i < tokenCount; i++) {
        switch (tokens[i].type) {
            case TOKEN_KEYWORD:
                printf("[KEYWORD] %s\n", tokens[i].value);
                break;
            case TOKEN_IDENTIFIER:
                printf("[IDENTIFIER] %s\n", tokens[i].value);
                break;
            case TOKEN_NUMBER:
                printf("[NUMBER] %s\n", tokens[i].value);
                break;
            case TOKEN_OPERATOR:
                printf("[OPERATOR] %s\n", tokens[i].value);
                break;
            case TOKEN_STRING:
                printf("[STRING] %s\n", tokens[i].value);
                break;
            case TOKEN_PUNCTUATION:
                printf("[PUNCTUATION] %s\n", tokens[i].value);
                break;
            case TOKEN_EOF:
                printf("[EOF]\n");
                break;
            default:
                printf("[INVALID]\n");
                break;
        }
    }
}

void freeTokens(Token *tokens) {
    // Currently, nothing needs to be freed as we are using stack-allocated tokens.
    // This function is included for completeness in case of future enhancement.
}