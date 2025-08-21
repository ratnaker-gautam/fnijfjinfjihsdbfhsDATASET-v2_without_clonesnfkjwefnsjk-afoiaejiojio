//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: portable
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
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char *word = NULL;
    int numWords = 0;
    WordCount *wordCounts = NULL;

    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open spam_words.txt\n");
        exit(1);
    }

    // read in all the spam words
    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        word = strtok(line, "\n");
        if (word!= NULL) {
            numWords++;
        }
    }
    rewind(fp);

    // allocate memory for the word counts array
    wordCounts = malloc(numWords * sizeof(WordCount));
    if (wordCounts == NULL) {
        printf("Error: could not allocate memory for wordCounts\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        word = strtok(line, "\n");
        if (word!= NULL) {
            int i;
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
    }
    fclose(fp);

    // sort the word counts array by word
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // print out the word counts
    printf("Spam word counts:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}