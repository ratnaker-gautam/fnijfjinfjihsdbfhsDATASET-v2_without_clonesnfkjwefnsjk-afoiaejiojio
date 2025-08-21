//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100

typedef struct {
    char *name;
    int line;
    int char_pos;
} Token;

Token tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *name, int line, int char_pos) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens.\n");
        exit(1);
    }
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].line = line;
    tokens[num_tokens].char_pos = char_pos;
    num_tokens++;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s (%d:%d)\n", tokens[i].name, tokens[i].line, tokens[i].char_pos);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[1024];
    int line_num = 1;
    int char_pos = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *p = line;
        while (*p!= '\0') {
            if (isalpha(*p)) {
                char word[1024];
                int word_len = 0;
                while (isalpha(*p)) {
                    word[word_len++] = tolower(*p);
                    p++;
                }
                word[word_len] = '\0';
                add_token(word, line_num, char_pos);
            }
            p++;
            char_pos++;
        }
        line_num++;
    }

    fclose(fp);

    print_tokens();

    return 0;
}