//Falcon-180B DATASET v1.0 Category: Text processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    char inputText[100000];
    char word[MAX_WORD_LENGTH];
    char delimiters[] = ",.?!;:\"'()[]{}<>";
    int numWords = 0;
    WordCount wordCounts[MAX_WORDS];

    printf("Enter a block of text:\n");
    fgets(inputText, sizeof(inputText), stdin);

    char* token = strtok(inputText, delimiters);
    while (token!= NULL) {
        strcpy(word, token);
        numWords++;

        int i;
        for (i = 0; i < numWords - 1; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }

        if (i == numWords - 1) {
            strcpy(wordCounts[numWords - 1].word, word);
            wordCounts[numWords - 1].count = 1;
        }

        token = strtok(NULL, delimiters);
    }

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}