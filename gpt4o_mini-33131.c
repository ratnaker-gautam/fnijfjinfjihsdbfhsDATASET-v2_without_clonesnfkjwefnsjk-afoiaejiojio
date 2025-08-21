//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

void loadDictionary(const char *filename, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int *wordCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Unable to open dictionary file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    *wordCount = 0;
    while (fgets(dictionary[*wordCount], MAX_WORD_LENGTH, file)) {
        // Removing newline character
        dictionary[*wordCount][strcspn(dictionary[*wordCount], "\n")] = '\0';
        (*wordCount)++;
        if (*wordCount >= DICTIONARY_SIZE) {
            fprintf(stderr, "Warning: Dictionary size limit reached. Some words may not be loaded.\n");
            break;
        }
    }
    fclose(file);
}

int checkWordInDictionary(char *word, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) {
            return 1; // Word found in dictionary
        }
    }
    return 0; // Word not found
}

void spellCheck(char *inputFileName, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int wordCount) {
    FILE *inputFile = fopen(inputFileName, "r");
    if (!inputFile) {
        fprintf(stderr, "Error: Unable to open input file %s\n", inputFileName);
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    int lineCount = 0;

    printf("Spell checking %s:\n", inputFileName);
    while (fscanf(inputFile, "%s", word) != EOF) {
        // Remove punctuation
        for (int i = 0; word[i]; i++) {
            if (ispunct(word[i])) {
                word[i] = '\0';
                break;
            }
        }

        // Check the spell
        if (!checkWordInDictionary(word, dictionary, wordCount)) {
            printf("Line %d: Misspelled word: %s\n", lineCount + 1, word);
        }
        if (strchr(word, '\n')) {
            lineCount++;
        }
    }
    fclose(inputFile);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int wordCount;

    // Load the dictionary
    loadDictionary(argv[1], dictionary, &wordCount);
    
    // Perform spell check on the input file
    spellCheck(argv[2], dictionary, wordCount);

    return EXIT_SUCCESS;
}