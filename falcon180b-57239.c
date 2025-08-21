//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

typedef struct {
    char *keyword;
    char *replacement;
} KeywordReplacement;

typedef struct {
    char *data;
    int len;
} Token;

char *read_line(FILE *fp) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, fp))!= -1) {
        if (read > 0 && line[read - 1] == '\n') {
            line[--read] = '\0';
        }
    }

    return line;
}

void tokenize(char *input, Token *tokens, int max_tokens) {
    int i = 0;
    char *token = strtok(input, " ");

    while (token!= NULL && i < max_tokens) {
        tokens[i].data = token;
        tokens[i++].len = strlen(token);

        token = strtok(NULL, " ");
    }
}

void replace_keywords(Token *tokens, int num_tokens, KeywordReplacement *replacements, int num_replacements) {
    for (int i = 0; i < num_replacements; i++) {
        for (int j = 0; j < num_tokens; j++) {
            if (strcmp(tokens[j].data, replacements[i].keyword) == 0) {
                strncpy(tokens[j].data, replacements[i].replacement, MAX_TOKEN_LEN);
                tokens[j].len = strlen(tokens[j].data);
            }
        }
    }
}

void print_tokens(Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s ", tokens[i].data);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_fp = fopen(argv[1], "r");
    if (input_fp == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_fp = fopen(argv[2], "w");
    if (output_fp == NULL) {
        printf("Error opening output file.\n");
        fclose(input_fp);
        return 1;
    }

    KeywordReplacement replacements[] = {{"the", "a"}, {"and", "or"}, {"to", "for"}};
    int num_replacements = sizeof(replacements) / sizeof(KeywordReplacement);

    char input_line[MAX_TOKEN_LEN];
    while (fgets(input_line, MAX_TOKEN_LEN, input_fp)!= NULL) {
        Token tokens[MAX_TOKENS];
        int num_tokens = 0;

        tokenize(input_line, tokens, MAX_TOKENS);
        replace_keywords(tokens, num_tokens, replacements, num_replacements);

        for (int i = 0; i < num_tokens; i++) {
            fprintf(output_fp, "%s ", tokens[i].data);
        }
        fprintf(output_fp, "\n");
    }

    fclose(input_fp);
    fclose(output_fp);

    return 0;
}