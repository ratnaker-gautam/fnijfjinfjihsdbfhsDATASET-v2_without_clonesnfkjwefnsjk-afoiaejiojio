//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 1000

// Function to clean and format the input word
void formatWord(char *word) {
    char *p = word;
    while (*p) {
        *p = tolower(*p);
        p++;
    }
    // Remove punctuation
    p = word;
    while (*p) {
        if (ispunct(*p)) {
            *p = '\0';
            break;
        }
        p++;
    }
}

// Load the dictionary into memory
int loadDictionary(const char *filename, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open dictionary file");
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) && count < MAX_DICTIONARY_SIZE) {
        formatWord(dictionary[count]);
        count++;
    }
    fclose(file);
    return count;
}

// Check if the word exists in the dictionary
int isWordInDictionary(const char *word, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Process the input text file and check for spelling errors
void checkSpelling(const char *inputFilename, const char *outputFilename, char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH], int dictSize) {
    FILE *inputFile = fopen(inputFilename, "r");
    FILE *outputFile = fopen(outputFilename, "w");
    if (!inputFile || !outputFile) {
        perror("Unable to open input or output file");
        return;
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(inputFile, "%99s", word) != EOF) {
        formatWord(word);
        if (!isWordInDictionary(word, dictionary, dictSize)) {
            fprintf(outputFile, "%s\n", word); // Write misspelled words to output file
        }
    }

    fclose(inputFile);
    fclose(outputFile);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <dictionary file> <input file> <output file>\n", argv[0]);
        return 1;
    }

    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictSize = loadDictionary(argv[1], dictionary);
    if (dictSize < 0) {
        return 1; // Error loading dictionary
    }

    checkSpelling(argv[2], argv[3], dictionary, dictSize);
    printf("Spell check completed. Check the output file for misspelled words.\n");

    return 0;
}