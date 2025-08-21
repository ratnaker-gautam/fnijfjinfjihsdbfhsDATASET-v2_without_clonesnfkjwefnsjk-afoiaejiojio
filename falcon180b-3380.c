//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define WORD_LENGTH 10

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

void countWords(char *text, WordCount *word_counts, int num_words) {
    char *token;
    int i;

    for (i = 0; i < num_words; i++) {
        word_counts[i].count = 0;
    }

    token = strtok(text, ",.!?;:");
    while (token!= NULL) {
        int j;

        for (j = 0; j < num_words; j++) {
            if (strcmp(token, word_counts[j].word) == 0) {
                word_counts[j].count++;
                break;
            }
        }

        if (j == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words!\n");
                exit(1);
            }

            strcpy(word_counts[num_words].word, token);
            num_words++;
        }

        token = strtok(NULL, ",.!?;:");
    }
}

void printTopWords(WordCount *word_counts, int num_words, int num_top_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compareWords);

    printf("Top %d words:\n", num_top_words);
    for (int i = 0; i < num_top_words && i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *fp;
    char ch;
    char text[100000];
    int num_words = 0;

    WordCount word_counts[MAX_WORDS];

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open file!\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalnum(ch)) {
            text[num_words++] = tolower(ch);
        }
    }

    text[num_words] = '\0';

    countWords(text, word_counts, num_words);
    printTopWords(word_counts, num_words, 10);

    fclose(fp);

    return 0;
}