//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct token {
    char *text;
    int type;
} Token;

typedef struct {
    int current_token;
    Token tokens[MAX_TOKENS];
} Parser;

void init_parser(Parser *parser) {
    parser->current_token = 0;
}

void push_token(Parser *parser, char *text, int type) {
    if (parser->current_token >= MAX_TOKENS) {
        printf("Error: Too many tokens\n");
        exit(1);
    }

    parser->tokens[parser->current_token].text = strdup(text);
    parser->tokens[parser->current_token].type = type;

    parser->current_token++;
}

Token *get_token(Parser *parser, int index) {
    if (index < 0 || index >= parser->current_token) {
        return NULL;
    }

    return &parser->tokens[index];
}

char *get_token_text(Token *token) {
    return token->text;
}

int get_token_type(Token *token) {
    return token->type;
}

void free_parser(Parser *parser) {
    for (int i = 0; i < parser->current_token; i++) {
        free(parser->tokens[i].text);
    }
}

int main() {
    FILE *file;
    char line[1024];
    char *filename = "example.txt";

    file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    Parser parser;
    init_parser(&parser);

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token_text = strtok(line, " ");

        while (token_text!= NULL) {
            if (strlen(token_text) > MAX_TOKEN_LENGTH) {
                printf("Error: Token too long\n");
                exit(1);
            }

            push_token(&parser, token_text, 1);

            token_text = strtok(NULL, " ");
        }
    }

    fclose(file);

    Token *name_token = get_token(&parser, 0);
    Token *email_token = get_token(&parser, 1);

    printf("Name: %s\n", get_token_text(name_token));
    printf("Email: %s\n", get_token_text(email_token));

    free_parser(&parser);

    return 0;
}