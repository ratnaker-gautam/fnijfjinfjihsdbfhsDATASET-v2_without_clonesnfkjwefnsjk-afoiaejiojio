//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000
#define MAX_WORDS 100

typedef struct {
    char word[MAX_SIZE];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = (const WordFrequency *) a;
    const WordFrequency *wordB = (const WordFrequency *) b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int getWordFrequency(char *text, WordFrequency *wordFrequency, int numWords) {
    char *token;
    int i = 0;
    int wordCount = 0;

    token = strtok(text, ",.!?;:\"'");
    while (token!= NULL && i < numWords) {
        int j;
        for (j = 0; j < strlen(token); j++) {
            if (!isalnum(token[j])) {
                token[j] = '\0';
            }
        }
        if (strlen(token) > 0) {
            strcpy(wordFrequency[i].word, token);
            wordFrequency[i].count++;
            wordCount++;
        }
        i++;
        token = strtok(NULL, ",.!?;:\"'");
    }

    return wordCount;
}

void printWordFrequency(WordFrequency *wordFrequency, int numWords) {
    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequency[i].word, wordFrequency[i].count);
    }
}

int main() {
    char text[MAX_SIZE];
    WordFrequency wordFrequency[MAX_WORDS];
    int numWords = 0;

    printf("Enter the text:\n");
    fgets(text, MAX_SIZE, stdin);

    numWords = getWordFrequency(text, wordFrequency, MAX_WORDS);

    printf("\nWord frequency:\n");
    printWordFrequency(wordFrequency, numWords);

    return 0;
}