//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 50000
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 50
#define THRESHOLD 0.5

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word_count *words;
int num_words;

void load_words(char *filename) {
    FILE *fp;
    char ch;
    char word[MAX_WORD_LENGTH];
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[i++] = tolower(ch);
        } else if (i > 0) {
            word[i] = '\0';
            words[num_words++] = (struct word_count) {.word = strdup(word),.count = 1};
            i = 0;
        }
    }

    if (i > 0) {
        word[i] = '\0';
        words[num_words++] = (struct word_count) {.word = strdup(word),.count = 1};
    }

    fclose(fp);
}

int is_spam(char *text) {
    int i, j;
    double spam_probability = 0.0;

    for (i = 0; i < num_words; i++) {
        for (j = 0; j <= strlen(text) - strlen(words[i].word); j++) {
            if (strncasecmp(text + j, words[i].word, strlen(words[i].word)) == 0) {
                spam_probability += log(1.0 / (double)words[i].count);
            }
        }
    }

    return spam_probability >= THRESHOLD;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    load_words(argv[1]);

    char text[10000];
    while (fgets(text, sizeof(text), stdin)!= NULL) {
        if (is_spam(text)) {
            printf("Spam detected!\n");
        }
    }

    return 0;
}