//Falcon-180B DATASET v1.0 Category: Text processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordCountA = (const WordCount*) a;
    const WordCount* wordCountB = (const WordCount*) b;

    return strcmp(wordCountA->word, wordCountB->word);
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[1000];
    int numWords = 0;

    printf("Enter text:\n");

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char* token = strtok(line, " \t\n\r\f");

        while (token!= NULL) {
            strcpy(word, token);

            int wordIndex = -1;

            for (int i = 0; i < numWords; i++) {
                if (strcmp(wordCounts[i].word, word) == 0) {
                    wordCounts[i].count++;
                    wordIndex = i;
                    break;
                }
            }

            if (wordIndex == -1) {
                if (numWords >= 1000) {
                    printf("Maximum number of words reached.\n");
                    break;
                }

                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " \t\n\r\f");
        }
    }

    printf("Word counts:\n");
    printWordCounts(wordCounts, numWords);

    return 0;
}