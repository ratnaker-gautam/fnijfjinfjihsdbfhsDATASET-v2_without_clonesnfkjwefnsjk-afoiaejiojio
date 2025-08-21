//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printWords(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char input[MAX_SENTENCES][MAX_WORD_LENGTH];
    int numWords = 0;
    char word[MAX_WORD_LENGTH];
    char *token;
    bool inWord = false;

    printf("Enter text to count words:\n");
    fgets(input[0], MAX_SENTENCES, stdin);

    token = strtok(input[0], ",.?!;:\"'()[]{}<>");
    while (token!= NULL) {
        if (inWord) {
            strcat(word, " ");
            strcat(word, token);
        } else {
            strcpy(word, token);
            inWord = true;
        }
        numWords++;
        token = strtok(NULL, ",.?!;:\"'()[]{}<>");
    }

    if (inWord) {
        strcat(word, " ");
        numWords++;
    }

    WordCount wordCounts[MAX_WORDS];
    memset(wordCounts, 0, sizeof(WordCount) * MAX_WORDS);

    for (int i = 0; i < numWords; i++) {
        char *p = word;
        while (*p!= '\0') {
            if (isalpha(*p)) {
                *p = tolower(*p);
            }
            p++;
        }
        int wordLen = strlen(word);

        for (int j = 0; j < MAX_WORD_LENGTH; j++) {
            if (j < wordLen) {
                wordCounts[i].word[j] = word[j];
            } else {
                wordCounts[i].word[j] = '\0';
            }
        }
        wordCounts[i].count++;
    }

    printWords(wordCounts, numWords);

    return 0;
}