//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000

// Sample dictionary words
const char *dictionary[DICTIONARY_SIZE] = {
    "hello", "world", "this", "is", "a",
    "simple", "spell", "checker", "example", "program",
    "recursion", "function", "test", "input", "output",
    "check", "word", "valid", "invalid", "data"
};

int totalWordsInDictionary = 20;

// Function prototype
int isValidWord(const char *word, int index);

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void checkSpelling(char *word, int index) {
    if (index < strlen(word)) {
        char tempWord[MAX_WORD_LENGTH];
        strncpy(tempWord, word + index, MAX_WORD_LENGTH);
        toLowerCase(tempWord);
        
        if (!isValidWord(tempWord, 0)) {
            printf("Incorrect spelling: %s\n", tempWord);
        } else {
            printf("Correct spelling: %s\n", tempWord);
        }
        checkSpelling(word, index + 1);
    }
}

int isValidWord(const char *word, int index) {
    if (index >= totalWordsInDictionary) {
        return 0; // Not found
    }
    if (strcmp(dictionary[index], word) == 0) {
        return 1; // Word found
    }
    return isValidWord(word, index + 1); // Recur to check next word
}

int main() {
    char input[MAX_WORD_LENGTH];

    printf("Enter a sentence to spell check: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = 0;

    printf("Spell checking...\n");
    checkSpelling(input, 0);

    return 0;
}