//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100

struct token {
    char *text;
    int length;
    int type;
};

enum {
    TOKEN_WORD,
    TOKEN_NUMBER,
    TOKEN_DATE,
    TOKEN_EMAIL,
    TOKEN_URL,
    TOKEN_PHONE,
    TOKEN_ADDRESS
};

void add_token(struct token *tokens, int *num_tokens, char *text, int type) {
    if (*num_tokens >= MAX_TOKENS) {
        printf("Error: too many tokens\n");
        exit(1);
    }
    struct token *new_token = realloc(tokens, sizeof(struct token) * (*num_tokens + 1));
    if (new_token == NULL) {
        printf("Error: out of memory\n");
        exit(1);
    }
    tokens = new_token;
    tokens[*num_tokens].text = strdup(text);
    tokens[*num_tokens].length = strlen(text);
    tokens[*num_tokens].type = type;
    (*num_tokens)++;
}

int main() {
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file\n");
        exit(1);
    }
    char line[1024];
    int num_tokens = 0;
    struct token *tokens = malloc(sizeof(struct token) * MAX_TOKENS);
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f");
        while (word!= NULL) {
            int word_len = strlen(word);
            if (isdigit(word[0])) {
                add_token(tokens, &num_tokens, word, TOKEN_NUMBER);
            } else if (word_len == 10 && word[2] == '/' && word[5] == '/') {
                add_token(tokens, &num_tokens, word, TOKEN_DATE);
            } else if (strchr(word, '@')!= NULL) {
                add_token(tokens, &num_tokens, word, TOKEN_EMAIL);
            } else if (strchr(word, '.')!= NULL && strchr(word, '@') == NULL) {
                add_token(tokens, &num_tokens, word, TOKEN_URL);
            } else if (word_len == 10 && isdigit(word[0])) {
                add_token(tokens, &num_tokens, word, TOKEN_PHONE);
            } else if (word_len >= 5 && isalpha(word[0]) && isalpha(word[word_len - 1])) {
                add_token(tokens, &num_tokens, word, TOKEN_WORD);
            }
            word = strtok(NULL, " \t\n\r\f");
        }
    }
    fclose(input_file);
    for (int i = 0; i < num_tokens; i++) {
        printf("Type: %d, Text: %s\n", tokens[i].type, tokens[i].text);
    }
    free(tokens);
    return 0;
}