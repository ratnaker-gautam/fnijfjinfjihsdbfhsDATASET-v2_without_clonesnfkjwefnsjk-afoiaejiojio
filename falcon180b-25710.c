//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: creative
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void addWord(WordCount* wordCounts, int numWords, char* word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    if (numWords < MAX_WORDS) {
        strcpy(wordCounts[numWords].word, word);
        wordCounts[numWords].count = 1;
        numWords++;
    }
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    printf("Enter text:\n");
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char* word = strtok(input, ",.?!;:");
        while (word!= NULL) {
            addWord(wordCounts, numWords, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    printWordCounts(wordCounts, numWords);

    return 0;
}