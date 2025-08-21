//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_LENGTH 100

typedef struct {
    char word[MAX_LENGTH];
    int count;
} WordCount;

void toLowerCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int findWord(WordCount* wordCounts, int numWords, const char* word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(WordCount* wordCounts, int* numWords, const char* word) {
    int index = findWord(wordCounts, *numWords, word);
    if (index != -1) {
        wordCounts[index].count++;
    } else {
        strcpy(wordCounts[*numWords].word, word);
        wordCounts[*numWords].count = 1;
        (*numWords)++;
    }
}

void displayWordCounts(WordCount* wordCounts, int numWords) {
    printf("\nWord Frequency Count:\n");
    printf("----------------------\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
    printf("----------------------\n");
}

void cleanString(char* str) {
    char* p = str;
    while (*p) {
        if (isalpha((unsigned char)*p) || isspace(*p)) {
            p++;
        } else {
            memmove(p, p + 1, strlen(p));
        }
    }
}

int main() {
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    char inputBuffer[1000];

    printf("Welcome to the Retro Word Frequency Counter!\n");
    printf("Type your text below (end with a single line containing 'END'):\n");

    while (1) {
        fgets(inputBuffer, sizeof(inputBuffer), stdin);
        
        if (strcmp(inputBuffer, "END\n") == 0) {
            break;
        }

        cleanString(inputBuffer);
        
        char* token = strtok(inputBuffer, " ");
        
        while (token != NULL) {
            toLowerCase(token);
            addWord(wordCounts, &numWords, token);
            token = strtok(NULL, " ");
        }
    }

    displayWordCounts(wordCounts, numWords);

    return 0;
}