//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordEntry;

WordEntry wordList[MAX_WORDS];
int wordCount = 0;

void addWord(const char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            wordList[i].count++;
            return;
        }
    }
    if (wordCount < MAX_WORDS) {
        strcpy(wordList[wordCount].word, word);
        wordList[wordCount].count = 1;
        wordCount++;
    } else {
        printf("Word list is full! Can't add more words.\n");
    }
}

void processText(const char *text) {
    char word[MAX_WORD_LENGTH];
    int index = 0;

    for (int i = 0; ; i++) {
        char c = text[i];
        if (isalnum(c)) {
            word[index++] = tolower(c); // Collecting the word
        } else if (index > 0) {
            word[index] = '\0'; // NUL-terminate the word
            addWord(word); // Add word to the list
            index = 0; // Reset index for the next word
        }
        if (c == '\0') break; // End of string
    }
}

void printWordCounts() {
    printf("\nWord Counts:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

int main() {
    const char *sampleText = "Hello world! Welcome to the world of C programming. "
                             "C programming is fun, and it offers a lot of creative possibilities!! "
                             "Hello again, world.";

    printf("Processing text:\n%s\n", sampleText);
    processText(sampleText);
    printWordCounts();

    return 0;
}