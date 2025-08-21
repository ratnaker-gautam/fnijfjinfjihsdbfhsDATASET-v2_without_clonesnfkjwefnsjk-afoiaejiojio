//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 30

typedef struct {
    char *word;
    int count;
} WordFreq;

WordFreq wordFreqs[MAX_WORDS];
int numWords = 0;

int compareWordFreqs(const void *a, const void *b) {
    const WordFreq *w1 = (const WordFreq *)a;
    const WordFreq *w2 = (const WordFreq *)b;
    return strcmp(w1->word, w2->word);
}

int main() {
    FILE *fp;
    char buf[256];
    char *token;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (fgets(buf, sizeof(buf), fp) != NULL) {
        for (token = strtok(buf, " ,.-!?;\n"); token != NULL; token = strtok(NULL, " ,.-!?;\n")) {
            if (strlen(token) > 0) {
                int i;
                for (i = 0; i < numWords; i++) {
                    if (strcmp(token, wordFreqs[i].word) == 0) {
                        wordFreqs[i].count++;
                        break;
                    }
                }
                if (i == numWords) {
                    if (numWords < MAX_WORDS) {
                        wordFreqs[numWords].word = strdup(token);
                        wordFreqs[numWords].count = 1;
                        numWords++;
                    } else {
                        printf("Warning: Maximum number of words reached (%d)\n", MAX_WORDS);
                    }
                }
            }
        }
    }

    fclose(fp);

    qsort(wordFreqs, numWords, sizeof(WordFreq), compareWordFreqs);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFreqs[i].word, wordFreqs[i].count);
    }

    return EXIT_SUCCESS;
}