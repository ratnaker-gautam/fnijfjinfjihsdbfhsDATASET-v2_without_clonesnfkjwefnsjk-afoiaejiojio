//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024
#define MAX_WORDS 100
#define MIN_LENGTH 3

struct word {
    char *word;
    int count;
};

struct word *words = NULL;
int num_words = 0;

void add_word(char *word) {
    struct word *new_word = (struct word *) malloc(sizeof(struct word));
    new_word->word = strdup(word);
    new_word->count = 1;
    words = (struct word *) realloc(words, sizeof(struct word) * ++num_words);
    words[num_words - 1] = *new_word;
}

int is_spam(char *text) {
    int i, j, k, len, count = 0;
    char *p, *q;

    len = strlen(text);
    if (len < MIN_LENGTH)
        return 0;

    for (i = 0; i < num_words; i++) {
        p = strstr(text, words[i].word);
        while (p!= NULL) {
            count++;
            p = strstr(p + 1, words[i].word);
        }
    }

    if (count >= 3)
        return 1;
    else
        return 0;
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char text[MAX_LENGTH];

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: %s not found\n", argv[1]);
        exit(1);
    }

    while (fgets(text, MAX_LENGTH, fp)!= NULL) {
        if (is_spam(text))
            printf("Spam detected!\n");
    }

    fclose(fp);
    return 0;
}