//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: excited
#include <stdio.h>   // For file operations and standard input/output
#include <stdlib.h>  // For memory allocation and exit functions
#include <string.h>  // For string manipulation
#include <ctype.h>   // For character testing

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_WORDS 10000
#define MAX_TEXT_LENGTH 1000

// Function declarations
void loadDictionary(char dictionary[][MAX_WORD_LENGTH], int *wordCount);
int spellCheck(const char *word, char dictionary[][MAX_WORD_LENGTH], int wordCount);
void toLowerCase(char *str);
void checkSpellingInFile(const char *filename, char dictionary[][MAX_WORD_LENGTH], int wordCount);

int main() {
    printf("✨ Welcome to the Fantastic Spell Checker! ✨\n");
    
    // Prepare the dictionary
    char dictionary[MAX_DICTIONARY_WORDS][MAX_WORD_LENGTH];
    int wordCount = 0;
    
    // Load the dictionary
    loadDictionary(dictionary, &wordCount);
    
    // Check spelling in the provided file
    const char *filename = "input.txt"; // File to be checked
    printf("📖 Checking the spelling in the file: '%s'...\n", filename);
    checkSpellingInFile(filename, dictionary, wordCount);
    
    printf("🎉 Spell checking completed! 🎉\n");
    return 0;
}

// Load the dictionary from a file
void loadDictionary(char dictionary[][MAX_WORD_LENGTH], int *wordCount) {
    FILE *file = fopen("dictionary.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "🚫 Error: Could not load the dictionary file! 🚫\n");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(dictionary[*wordCount], MAX_WORD_LENGTH, file)) {
        // Remove newline character
        dictionary[*wordCount][strcspn(dictionary[*wordCount], "\n")] = 0;
        (*wordCount)++;
        if (*wordCount >= MAX_DICTIONARY_WORDS) break; // Prevent overflow
    }
    
    fclose(file);
    printf("📚 Loaded %d words into the dictionary! 📚\n", *wordCount);
}

// Convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Check if a word exists in the dictionary
int spellCheck(const char *word, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Found! The word is spelled correctly.
        }
    }
    return 0; // Not found! The word is misspelled.
}

// Check the spelling in the input text file
void checkSpellingInFile(const char *filename, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "🚫 Error: Could not open the file '%s'! 🚫\n", filename);
        return;
    }

    char text[MAX_TEXT_LENGTH];
    while (fgets(text, sizeof(text), file)) {
        char *word = strtok(text, " ,.!?;:\n");
        while (word != NULL) {
            char lowerWord[MAX_WORD_LENGTH];
            strcpy(lowerWord, word);
            toLowerCase(lowerWord);

            // Check spelling
            if (!spellCheck(lowerWord, dictionary, wordCount)) {
                printf("❌ Misspelled word found: '%s'\n", word);
            }
            word = strtok(NULL, " ,.!?;:\n");
        }
    }

    fclose(file);
}