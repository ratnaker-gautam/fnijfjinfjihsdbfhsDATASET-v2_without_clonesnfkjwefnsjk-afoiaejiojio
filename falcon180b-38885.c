//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *text;
    int length;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *text, int length) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    tokens[num_tokens].text = strndup(text, length);
    tokens[num_tokens].length = length;
    num_tokens++;
}

int main() {
    char *input_text = "John Doe\n"
                        "123 Main St.\n"
                        "Anytown, USA 12345\n"
                        "johndoe@email.com\n"
                        "555-555-5555\n";
    int input_length = strlen(input_text);

    char *token_text = input_text;
    int token_length = 0;

    while (token_text < input_text + input_length) {
        char ch = *token_text;
        if (isspace(ch)) {
            add_token(token_text, token_length);
            token_text++;
            token_length = 0;
        } else {
            token_length++;
            token_text++;
        }
    }

    printf("Number of tokens: %d\n", num_tokens);

    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %.*s\n", i, tokens[i].length, tokens[i].text);
    }

    return 0;
}