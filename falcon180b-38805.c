//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char *text, WordCount *wordCounts, int numWords) {
    char *word = strtok(text, " \t\n\r\f\v,.?!;:");

    while (word!= NULL) {
        int index = 0;
        while (index < numWords && strcmp(word, wordCounts[index].word)!= 0) {
            index++;
        }

        if (index == numWords) {
            strcpy(wordCounts[numWords - 1].word, word);
            wordCounts[numWords - 1].count = 1;
            numWords++;
        } else {
            wordCounts[index].count++;
        }

        word = strtok(NULL, " \t\n\r\f\v,.?!;:");
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char text[1000000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);

    int numWords = 0;
    WordCount wordCounts[100];

    char *word = strtok(text, " \t\n\r\f\v,.?!;:");
    while (word!= NULL) {
        if (numWords == 100) {
            printf("Error: Too many unique words.\n");
            return 1;
        }

        strcpy(wordCounts[numWords].word, word);
        wordCounts[numWords].count = 1;
        numWords++;

        word = strtok(NULL, " \t\n\r\f\v,.?!;:");
    }

    countWords(text, wordCounts, numWords);
    printWordCounts(wordCounts, numWords);

    return 0;
}