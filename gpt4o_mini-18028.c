//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_NUM_TOKENS 100

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SEPARATOR,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

void tokenize(const char *line, Token tokens[], int *numTokens);
void printToken(const Token *token);
void parse(const char *filename);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse(argv[1]);

    return EXIT_SUCCESS;
}

void parse(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_NUM_TOKENS];
    int numTokens;

    while (fgets(line, sizeof(line), file)) {
        // Remove newline character
        line[strcspn(line, "\n")] = 0; 
        
        tokenize(line, tokens, &numTokens);

        printf("Tokens in line: \n");
        for (int i = 0; i < numTokens; i++) {
            printToken(&tokens[i]);
        }
        printf("\n");
    }

    fclose(file);
}

void tokenize(const char *line, Token tokens[], int *numTokens) {
    *numTokens = 0;

    // Simple tokenizer
    char *ptr = (char *)line;

    while (*ptr) {
        while (isspace(*ptr)) ptr++; // Skip whitespace

        if (*ptr == '\0') break;

        // Handle keywords and identifiers
        if (isalpha(*ptr) || *ptr == '_') {
            char *start = ptr;
            while (isalnum(*ptr) || *ptr == '_') ptr++;
            int len = ptr - start;
            strncpy(tokens[*numTokens].value, start, len);
            tokens[*numTokens].value[len] = '\0';
            tokens[*numTokens].type = TOKEN_IDENTIFIER; // Simplifying: no keyword check
            (*numTokens)++;
        }
        // Handle numbers
        else if (isdigit(*ptr)) {
            char *start = ptr;
            while (isdigit(*ptr)) ptr++;
            int len = ptr - start;
            strncpy(tokens[*numTokens].value, start, len);
            tokens[*numTokens].value[len] = '\0';
            tokens[*numTokens].type = TOKEN_NUMBER;
            (*numTokens)++;
        }
        // Handle operators
        else if (strchr("+-*/=><!%", *ptr)) {
            tokens[*numTokens].value[0] = *ptr;
            tokens[*numTokens].value[1] = '\0';
            tokens[*numTokens].type = TOKEN_OPERATOR;
            (*numTokens)++;
            ptr++;
        }
        // Handle separators
        else if (strchr("();,{}", *ptr)) {
            tokens[*numTokens].value[0] = *ptr;
            tokens[*numTokens].value[1] = '\0';
            tokens[*numTokens].type = TOKEN_SEPARATOR;
            (*numTokens)++;
            ptr++;
        }
        // Unknown token
        else {
            tokens[*numTokens].value[0] = *ptr;
            tokens[*numTokens].value[1] = '\0';
            tokens[*numTokens].type = TOKEN_UNKNOWN;
            (*numTokens)++;
            ptr++;
        }
    }
}

void printToken(const Token *token) {
    const char *typeNames[] = {
        "Keyword",
        "Identifier",
        "Number",
        "Operator",
        "Separator",
        "Unknown"
    };

    printf("Token: '%s' , Type: %s\n", token->value, typeNames[token->type]);
}