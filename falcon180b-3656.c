//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 64
#define MAX_WORDS 10000
#define MAX_WORD_LEN 64

typedef struct {
    char *word;
    int count;
} Word;

typedef struct {
    char *token;
    int word_index;
} Token;

int main() {
    FILE *f;
    char line[1024];
    char *tokens[MAX_TOKENS];
    Word words[MAX_WORDS];
    int num_tokens, num_words;
    int i, j, k;
    int spam_score = 0;

    f = fopen("spam_corpus.txt", "r");
    if (f == NULL) {
        printf("Error: unable to open spam corpus file.\n");
        exit(1);
    }

    num_tokens = 0;
    num_words = 0;

    while (fgets(line, sizeof(line), f)) {
        char *p = line;
        while (*p!= '\0') {
            if (isalpha(*p) || isdigit(*p)) {
                p++;
            } else if (isblank(*p)) {
                p++;
            } else {
                p++;
            }
        }
        num_tokens += p - line;
    }
    rewind(f);

    for (i = 0; i < num_tokens; i++) {
        if (fgets(line, sizeof(line), f) == NULL) {
            printf("Error: unable to read spam corpus file.\n");
            exit(1);
        }
        tokens[i] = strtok(line, " \t\n\r\f\v,.?!;:");
    }

    for (i = 0; i < num_tokens; i++) {
        for (j = 0; j < num_words; j++) {
            if (strcmp(tokens[i], words[j].word) == 0) {
                words[j].count++;
                break;
            }
        }
        if (j == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in spam corpus file.\n");
                exit(1);
            }
            strcpy(words[num_words].word, tokens[i]);
            words[num_words].count = 1;
            num_words++;
        }
    }

    for (i = 0; i < num_tokens; i++) {
        for (j = 0; j < num_words; j++) {
            if (strcmp(tokens[i], words[j].word) == 0) {
                Token *t = (Token *)malloc(sizeof(Token));
                t->token = tokens[i];
                t->word_index = j;
                spam_score += words[j].count;
                break;
            }
        }
    }

    printf("Spam score: %d\n", spam_score);

    return 0;
}