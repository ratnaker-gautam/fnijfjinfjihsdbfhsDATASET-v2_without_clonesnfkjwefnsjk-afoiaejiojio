//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    return strcmp(wc1->word, wc2->word);
}

void process_line(char *line, WordCount *word_counts, int num_word_counts) {
    char *token;
    int i;

    token = strtok(line, ",.!?;:");
    while (token!= NULL) {
        for (i = 0; i < num_word_counts; i++) {
            if (strcmp(token, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }

        if (i == num_word_counts) {
            if (num_word_counts >= MAX_WORD_LEN) {
                printf("Too many unique words, cannot add '%s'\n", token);
            } else {
                strcpy(word_counts[num_word_counts].word, token);
                word_counts[num_word_counts].count = 1;
                num_word_counts++;
            }
        }

        token = strtok(NULL, ",.!?;:");
    }
}

int main() {
    FILE *fp;
    char line[MAX_LINES];
    WordCount word_counts[MAX_WORD_LEN];
    int num_word_counts = 0;

    fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error opening logfile.txt\n");
        return 1;
    }

    while (fgets(line, MAX_LINES, fp)!= NULL) {
        process_line(line, word_counts, num_word_counts);
    }

    fclose(fp);

    qsort(word_counts, num_word_counts, sizeof(WordCount), compare_words);

    printf("Word count:\n");
    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}