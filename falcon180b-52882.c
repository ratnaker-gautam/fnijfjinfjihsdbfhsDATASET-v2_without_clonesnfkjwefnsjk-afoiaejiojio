//Falcon-180B DATASET v1.0 Category: Text processing ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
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

int main() {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if ((fp = fopen("input.txt", "r")) == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        token = strtok(line, " \t\r\n\f\v.,!?;:\"'()[]{}<>");

        while (token!= NULL) {
            numWords++;

            if (numWords >= MAX_WORDS) {
                printf("Exceeded maximum number of words (%d).\n", MAX_WORDS);
                exit(1);
            }

            strcpy(words[numWords - 1].word, token);
            words[numWords - 1].count = 1;

            token = strtok(NULL, " \t\r\n\f\v.,!?;:\"'()[]{}<>");
        }
    }

    fclose(fp);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word count:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}