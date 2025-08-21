//Falcon-180B DATASET v1.0 Category: Text processing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char inputText[MAX_WORDS][MAX_WORD_LENGTH];
    int numWords = 0;
    char word[MAX_WORD_LENGTH];
    while (fgets(word, MAX_WORD_LENGTH, stdin)!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }
        strcpy(inputText[numWords], word);
        numWords++;
    }
    WordCount wordCounts[MAX_WORDS];
    memset(wordCounts, 0, sizeof(wordCounts));
    for (int i = 0; i < numWords; i++) {
        char *token = strtok(inputText[i], ",.!?;:\"'");
        while (token!= NULL) {
            int j;
            for (j = 0; j < MAX_WORD_LENGTH && token[j]!= '\0'; j++) {
                if (!isalpha(token[j])) {
                    token[j] = '\0';
                }
            }
            int wordIndex = 0;
            while (wordCounts[wordIndex].count!= 0 && strcmp(wordCounts[wordIndex].word, token)!= 0) {
                wordIndex++;
            }
            if (wordCounts[wordIndex].count == 0) {
                strcpy(wordCounts[wordIndex].word, token);
            }
            wordCounts[wordIndex].count++;
            token = strtok(NULL, ",.!?;:\"'");
        }
    }
    printWordCounts(wordCounts, numWords);
    return 0;
}