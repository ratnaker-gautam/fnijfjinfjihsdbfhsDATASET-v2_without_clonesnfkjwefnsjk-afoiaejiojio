//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MIN_WORD_LENGTH 3
#define NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[NUM_WORDS];
    int numWords = 0;
    int i;

    fp = fopen("spam_data.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open spam_data.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (strlen(token) >= MIN_WORD_LENGTH) {
                strcpy(word, token);
                for (i = 0; i < numWords; i++) {
                    if (strcmp(word, wordCounts[i].word) == 0) {
                        wordCounts[i].count++;
                        break;
                    }
                }
                if (i == numWords) {
                    strcpy(wordCounts[numWords].word, word);
                    wordCounts[numWords].count = 1;
                    numWords++;
                }
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}