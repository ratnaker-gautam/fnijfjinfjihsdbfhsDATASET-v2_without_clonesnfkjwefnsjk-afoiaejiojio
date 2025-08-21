//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCES 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        wordCounts[i].word[0] = '\0';
        wordCounts[i].count = 0;
    }
}

void processWord(char* word, WordCount* wordCounts) {
    char lowerCaseWord[MAX_WORD_LENGTH];
    strcpy(lowerCaseWord, word);
    for (int i = 0; i < strlen(lowerCaseWord); i++) {
        lowerCaseWord[i] = tolower(lowerCaseWord[i]);
    }
    int wordLength = strlen(lowerCaseWord);
    if (wordLength > MAX_WORD_LENGTH) {
        return;
    }
    strcpy(wordCounts[wordLength].word, lowerCaseWord);
    wordCounts[wordLength].count++;
}

void printWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    char sentence[MAX_SENTENCES];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCES, stdin);
    char* token = strtok(sentence, " ");
    WordCount wordCounts[MAX_WORD_LENGTH];
    initializeWordCounts(wordCounts);
    while (token!= NULL) {
        processWord(token, wordCounts);
        token = strtok(NULL, " ");
    }
    printWordCounts(wordCounts);
    return 0;
}