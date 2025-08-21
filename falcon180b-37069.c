//Falcon-180B DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LEN];
    int i, j, k;
    WordCount words[MAX_WORDS];

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
        strcpy(words[i].word, "");
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        j = 0;
        k = 0;
        while ((word[k] = tolower(line[j++]))!= '\0') {
            if (k == MAX_WORD_LEN - 1) {
                break;
            }
        }
        word[k] = '\0';

        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
    }

    fclose(fp);

    qsort(words, MAX_WORDS, sizeof(WordCount), compareWords);

    printf("Word Count:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}