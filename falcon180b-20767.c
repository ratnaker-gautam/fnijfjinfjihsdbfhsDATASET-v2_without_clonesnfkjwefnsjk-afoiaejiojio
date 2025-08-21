//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 10000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *word;
    int count;
} Token;

void init_token(Token *t, char *s) {
    t->word = strdup(s);
    t->count = 0;
}

void free_token(Token *t) {
    free(t->word);
}

int compare_tokens(const void *a, const void *b) {
    Token *ta = (Token *)a;
    Token *tb = (Token *)b;
    return strcmp(ta->word, tb->word);
}

int main() {
    FILE *f;
    char line[1024];
    char word[MAX_TOKEN_LEN];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;
    int i, j;

    f = fopen("input.txt", "r");
    if (f == NULL) {
        fprintf(stderr, "Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), f)!= NULL) {
        char *p = line;
        while (*p!= '\0') {
            if (isalnum(*p)) {
                strncpy(word, p, MAX_TOKEN_LEN);
                word[MAX_TOKEN_LEN - 1] = '\0';
                for (i = 0; i < num_tokens; i++) {
                    if (strcmp(tokens[i].word, word) == 0) {
                        tokens[i].count++;
                        break;
                    }
                }
                if (i == num_tokens) {
                    init_token(&tokens[num_tokens], word);
                    num_tokens++;
                }
            }
            p++;
        }
    }

    qsort(tokens, num_tokens, sizeof(Token), compare_tokens);

    for (i = 0; i < num_tokens; i++) {
        printf("%s: %d\n", tokens[i].word, tokens[i].count);
    }

    for (i = 0; i < num_tokens; i++) {
        free_token(&tokens[i]);
    }

    fclose(f);
    return 0;
}