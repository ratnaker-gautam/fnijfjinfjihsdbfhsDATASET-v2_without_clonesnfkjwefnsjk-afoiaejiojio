//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 128
#define MAX_TOKENS 256

typedef struct {
    char name[MAX_TOKEN_LENGTH];
    char type[MAX_TOKEN_LENGTH];
    int size;
} Token;

void parse_line(char *line, Token tokens[MAX_TOKENS], int *num_tokens);
void parse_token(char *token, Token *token_out);

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int num_tokens;

    fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("Error: Unable to open resume file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        parse_line(line, tokens, &num_tokens);

        for (int i = 0; i < num_tokens; i++) {
            printf("%s: %s, %d bytes\n", tokens[i].name, tokens[i].type, tokens[i].size);
        }

        memset(tokens, 0, sizeof(tokens));
    }

    fclose(fp);

    return 0;
}

void parse_line(char *line, Token tokens[MAX_TOKENS], int *num_tokens) {
    char token[MAX_TOKEN_LENGTH];
    int current_token_index = 0;

    *num_tokens = 0;

    while (*line != '\0') {
        *token = *line;

        if (isspace((unsigned char)*line)) {
            if (current_token_index > 0) {
                parse_token(tokens[current_token_index].name, &tokens[current_token_index]);
                current_token_index--;
            }
            line++;
            continue;
        }

        parse_token(token, &tokens[current_token_index]);
        current_token_index++;
        (*num_tokens)++;

        line++;
    }

    if (current_token_index > 0) {
        parse_token(tokens[current_token_index].name, &tokens[current_token_index]);
    }
}

void parse_token(char *token, Token *token_out) {
    char *start = token;
    char *end;

    while (*token != '\0' && isalnum((unsigned char)*token)) {
        token++;
    }

    *token = '\0';

    end = token;
    while (*end != '\0' && isspace((unsigned char)*end)) {
        end--;
    }

    *end = '\0';

    strcpy(token_out->name, start);

    if (strcmp(token_out->name, "int") == 0 || strcmp(token_out->name, "char") == 0 ||
        strcmp(token_out->name, "float") == 0 || strcmp(token_out->name, "double") == 0) {
        token_out->size = sizeof(int);
    } else if (strcmp(token_out->name, "struct") == 0) {
        token_out->size = -1;
    } else {
        parse_token(token + 1, token_out);
        token_out->size = atoi(token);
    }

    parse_token(token + (token_out->size + 1), token_out);
    strcpy(token_out->type, "unknown");
}