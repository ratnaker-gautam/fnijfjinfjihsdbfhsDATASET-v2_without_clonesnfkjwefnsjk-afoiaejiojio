//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS   1000

struct WordCount {
    char word[MAX_WORD_LEN];
    int count;
};

struct WordCount wordList[MAX_WORDS];
int wordCount = 0;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int findWord(const char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(const char *word) {
    int index = findWord(word);
    if (index != -1) {
        wordList[index].count++;
    } else {
        if (wordCount < MAX_WORDS) {
            strncpy(wordList[wordCount].word, word, MAX_WORD_LEN);
            wordList[wordCount].word[MAX_WORD_LEN - 1] = '\0'; // Ensure null termination
            wordList[wordCount].count = 1;
            wordCount++;
        } else {
            fprintf(stderr, "Warning: Maximum word limit reached, unable to add '%s'\n", word);
        }
    }
}

void printWordFrequencies() {
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

void processInput() {
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char *word = strtok(buffer, " \n");
        while (word != NULL) {
            char cleanWord[MAX_WORD_LEN] = {0};
            int j = 0;

            // Remove any punctuation
            for (int i = 0; word[i]; i++) {
                if ((word[i] >= 'a' && word[i] <= 'z') || 
                    (word[i] >= 'A' && word[i] <= 'Z')) {
                    cleanWord[j++] = word[i];
                }
            }
            cleanWord[j] = '\0'; // Null terminate the cleaned word

            if (cleanWord[0] != '\0') {
                toLowerCase(cleanWord);
                addWord(cleanWord);
            }

            word = strtok(NULL, " \n");
        }
    }
}

int main() {
    printf("Enter text (Ctrl+D to end input):\n");
    processInput();
    
    printf("\nWord Frequencies:\n");
    printWordFrequencies();
    
    return 0;
}