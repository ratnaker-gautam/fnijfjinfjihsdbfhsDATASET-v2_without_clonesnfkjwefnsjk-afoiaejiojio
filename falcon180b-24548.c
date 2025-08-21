//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int freq;
} WordFreq;

int compareWords(const void *a, const void *b) {
    WordFreq *wordA = (WordFreq *)a;
    WordFreq *wordB = (WordFreq *)b;

    if (wordA->freq > wordB->freq) {
        return -1;
    } else if (wordA->freq < wordB->freq) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *fp;
    char line[1000];
    char *word;
    int i, j, k, numWords = 0;
    WordFreq words[MAX_WORDS];

    fp = fopen("spam.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read in spam words
    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].freq++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].freq = 1;
                numWords++;
                if (numWords >= MAX_WORDS) {
                    printf("Max number of words reached.\n");
                    exit(1);
                }
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordFreq), compareWords);

    // Print top 10 spam words
    printf("Top 10 Spam Words:\n");
    for (i = 0; i < 10 && i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].freq);
    }

    return 0;
}