//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000

// Function declarations
void loadDictionary(const char *filename);
int checkSpelling(const char *word);
void toLowerCase(char *word);
void trimNewline(char *str);

char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
int dictionaryCount = 0;

// Load the dictionary from a file
void loadDictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[dictionaryCount], MAX_WORD_LENGTH, file) != NULL) {
        trimNewline(dictionary[dictionaryCount]);
        toLowerCase(dictionary[dictionaryCount]);
        dictionaryCount++;
        if (dictionaryCount >= DICTIONARY_SIZE) {
            printf("Dictionary size limit reached: %d\n", DICTIONARY_SIZE);
            break;
        }
    }
    
    fclose(file);
    printf("Loaded %d words from the dictionary.\n", dictionaryCount);
}

// Check if the provided word is in the loaded dictionary
int checkSpelling(const char *word) {
    char lowerWord[MAX_WORD_LENGTH];
    strcpy(lowerWord, word);
    toLowerCase(lowerWord);

    for (int i = 0; i < dictionaryCount; i++) {
        if (strcmp(lowerWord, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Convert a string to lowercase
void toLowerCase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower((unsigned char)word[i]);
    }
}

// Remove newline character from string
void trimNewline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

// Main function to run the spell checker
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Load the dictionary
    loadDictionary(argv[1]);

    FILE *textFile = fopen(argv[2], "r");
    if (!textFile) {
        fprintf(stderr, "Could not open text file: %s\n", argv[2]);
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    printf("Starting spell check on file: %s\n", argv[2]);
    printf("--------------------------------------------------\n");

    while (fscanf(textFile, "%99s", word) == 1) {
        trimNewline(word);
        if (!checkSpelling(word)) {
            printf("Misspelled word: '%s'\n", word);
        } else {
            printf("Correctly spelled word: '%s'\n", word);
        }
    }

    fclose(textFile);
    printf("Spell check complete.\n");
    return 0;
}