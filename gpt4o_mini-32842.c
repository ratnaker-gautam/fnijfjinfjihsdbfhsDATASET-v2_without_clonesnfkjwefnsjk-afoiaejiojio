//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 100

typedef struct {
    char *text;
    int type; // 0 - identifier, 1 - keyword, 2 - operator, 3 - literal
} Token;

Token *tokenize(const char *line, int *num_tokens) {
    Token *tokens = malloc(MAX_WORDS * sizeof(Token));
    *num_tokens = 0;

    char *word = strtok(strdup(line), " \n");
    while (word != NULL) {
        tokens[*num_tokens].text = strdup(word);
        tokens[*num_tokens].type = -1;

        // Simple classification
        if (strcmp(word, "if") == 0 || strcmp(word, "else") == 0 || 
            strcmp(word, "while") == 0 || strcmp(word, "return") == 0) {
            tokens[*num_tokens].type = 1; // Keyword
        } else if (strspn(word, "0123456789") == strlen(word)) {
            tokens[*num_tokens].type = 3; // Literal
        } else if (strchr("+-*/=", word[0])) {
            tokens[*num_tokens].type = 2; // Operator
        } else {
            tokens[*num_tokens].type = 0; // Identifier
        }

        (*num_tokens)++;
        word = strtok(NULL, " \n");
    }

    return tokens;
}

void print_tokens(Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        printf("Token: %s, Type: %d\n", tokens[i].text, tokens[i].type);
    }
}

void free_tokens(Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].text);
    }
    free(tokens);
}

int main() {
    char line[MAX_LINE_LENGTH];
    int num_tokens;

    printf("===== C Syntax Tokenizer =====\n");

    while (1) {
        printf("Enter a line of C code (or 'exit' to quit): ");
        if (!fgets(line, MAX_LINE_LENGTH, stdin)) {
            break; // EOF or error
        }

        if (strcmp(line, "exit\n") == 0) {
            break;
        }

        Token *tokens = tokenize(line, &num_tokens);
        printf("Extracted Tokens:\n");
        print_tokens(tokens, num_tokens);
        free_tokens(tokens, num_tokens);
    }

    return 0;
}