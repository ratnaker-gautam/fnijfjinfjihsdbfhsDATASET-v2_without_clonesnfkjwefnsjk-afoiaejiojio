//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100

typedef struct token {
    char *word;
    int is_keyword;
} Token;

Token *tokens = NULL;
int num_tokens = 0;

void add_token(char *word, int is_keyword) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }
    Token *new_token = (Token *) malloc(sizeof(Token));
    new_token->word = strdup(word);
    new_token->is_keyword = is_keyword;
    tokens[num_tokens++] = *new_token;
}

int is_keyword(char *word) {
    char *keywords[] = {"int", "float", "double", "char", "bool", "void", "if", "else", "while", "for", "return", "main", "printf", "scanf", "include", "using", "namespace", NULL};
    int i;
    for (i = 0; keywords[i]!= NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void parse_line(char *line) {
    char *word = strtok(line, " \t\n\r\f\v");
    while (word!= NULL) {
        add_token(word, is_keyword(word));
        word = strtok(NULL, " \t\n\r\f\v");
    }
}

void print_tokens() {
    int i;
    for (i = 0; i < num_tokens; i++) {
        printf("%s ", tokens[i].word);
    }
    printf("\n");
}

int main() {
    FILE *file;
    char line[1024];
    file = fopen("example.c", "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), file)!= NULL) {
        parse_line(line);
    }
    fclose(file);
    print_tokens();
    return 0;
}