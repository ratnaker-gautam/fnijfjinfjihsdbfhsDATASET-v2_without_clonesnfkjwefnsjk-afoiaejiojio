//Falcon-180B DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *fp;
    char line[1024];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: too many words in input file.\n");
                exit(1);
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}