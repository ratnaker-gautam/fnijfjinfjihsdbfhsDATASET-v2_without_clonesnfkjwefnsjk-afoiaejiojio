//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 2048
#define MAX_TOKENS 1000

// Structure to hold a token
typedef struct {
    char *text;
    int length;
} Token;

// Function prototypes
void get_token(char *line, int *index, Token *token);
void free_token(Token *token);
void print_tokens(Token *tokens, int num_tokens);

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Parse each line into tokens
        int index = 0;
        while (index < MAX_LINE_LENGTH) {
            get_token(line, &index, &tokens[num_tokens]);
            num_tokens++;
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: too many tokens in line.\n");
                exit(1);
            }
        }
    }

    // Print the tokens
    print_tokens(tokens, num_tokens);

    // Close the input file
    fclose(file);

    return 0;
}

void get_token(char *line, int *index, Token *token) {
    char *start = line + *index;
    char *end;

    // Skip leading whitespace
    while (*index < MAX_LINE_LENGTH && isspace(line[*index])) {
        (*index)++;
    }

    if (*index >= MAX_LINE_LENGTH) {
        token->text = NULL;
        token->length = 0;
        return;
    }

    end = start;
    while (*index < MAX_LINE_LENGTH &&!isspace(line[*index])) {
        (*index)++;
        end++;
    }

    token->text = start;
    token->length = end - start;
}

void free_token(Token *token) {
    if (token->text!= NULL) {
        free(token->text);
        token->text = NULL;
        token->length = 0;
    }
}

void print_tokens(Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s\n", tokens[i].text);
    }
}