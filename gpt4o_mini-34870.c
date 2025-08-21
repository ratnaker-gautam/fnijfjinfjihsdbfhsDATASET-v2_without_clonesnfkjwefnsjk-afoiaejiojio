//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

// Function to read dictionary words from a file into an array
int loadDictionary(const char *filename, char dictionary[MAX_NUM_WORDS][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open the dictionary file %s\n", filename);
        return 0;
    }
    
    int wordCount = 0;
    while (fgets(dictionary[wordCount], MAX_WORD_LENGTH, file) && wordCount < MAX_NUM_WORDS) {
        // Remove newline character from the word
        dictionary[wordCount][strcspn(dictionary[wordCount], "\n")] = 0; 
        wordCount++;
    }
    
    fclose(file);
    return wordCount;
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word, char dictionary[MAX_NUM_WORDS][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1;  // Word found
        }
    }
    return 0;  // Word not found
}

// Function to suggest similar words (basic implementation)
void suggestSimilarWords(const char *wrongWord, char dictionary[MAX_NUM_WORDS][MAX_WORD_LENGTH], int dictSize) {
    printf("Did you mean:\n");
    for (int i = 0; i < dictSize; i++) {
        const char *correctWord = dictionary[i];
        // Simple similarity check: words with the same first letter and same length
        if (correctWord[0] == wrongWord[0] && strlen(correctWord) == strlen(wrongWord)) {
            printf(" - %s\n", correctWord);
        }
    }
}

// Function to spell-check a given text
void spellCheckText(const char *text, char dictionary[MAX_NUM_WORDS][MAX_WORD_LENGTH], int dictSize) {
    char word[MAX_WORD_LENGTH];
    int index = 0;

    for (int i = 0; ; i++) {
        if (text[i] == ' ' || text[i] == '\0' || text[i] == '\n') {
            // End of a word
            word[index] = '\0';  // Null-terminate the current word
            
            if (index > 0 && !isWordInDictionary(word, dictionary, dictSize)) {
                printf("Misspelled word: %s\n", word);
                suggestSimilarWords(word, dictionary, dictSize);
            }
            
            if (text[i] == '\0') {
                break;  // End of text
            }
            
            index = 0;  // Reset for next word
        } else {
            // Continue building the word
            word[index++] = text[i];
        }
    }
}

int main() {
    char dictionary[MAX_NUM_WORDS][MAX_WORD_LENGTH];
    const char *dictFileName = "dictionary.txt";

    int dictSize = loadDictionary(dictFileName, dictionary);
    if (dictSize == 0) {
        return EXIT_FAILURE;  // Exit if dictionary didn't load
    }

    // Example text to spell-check
    const char *textToCheck = "This is a text with sme misspelled words and some correct words.";
    
    printf("Spell checking the following text:\n%s\n\n", textToCheck);
    spellCheckText(textToCheck, dictionary, dictSize);

    return EXIT_SUCCESS;
}