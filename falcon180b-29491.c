//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORDS_PER_LINE 50

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printWords(WordCount *words, int count) {
    qsort(words, count, sizeof(WordCount), compareWords);
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *words[MAX_WORDS_PER_LINE];
    int numWords = 0;
    int wordLengths[MAX_WORDS_PER_LINE];
    int maxWordLength = 0;
    int totalWordCount = 0;
    WordCount wordCounts[MAX_WORDS_PER_LINE];

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v,.?!;:\"'");
        while (token!= NULL) {
            int length = strlen(token);
            if (length > maxWordLength) {
                maxWordLength = length;
            }
            totalWordCount++;

            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i], token) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }

            if (numWords < MAX_WORDS_PER_LINE) {
                words[numWords] = strdup(token);
                wordLengths[numWords] = length;
                wordCounts[numWords].word = words[numWords];
                wordCounts[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " \t\n\r\f\v,.?!;:\"'");
        }
    }

    printf("Total words: %d\n", totalWordCount);
    printf("Longest word length: %d\n", maxWordLength);

    printWords(wordCounts, numWords);

    for (int i = 0; i < numWords; i++) {
        free(words[i]);
    }
    free(wordCounts);

    return 0;
}