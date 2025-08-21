//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to check if a word exists in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to load the dictionary from a file
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Unable to open dictionary file: %s\n", filename);
        return -1;
    }

    int count = 0;
    while (count < MAX_DICTIONARY_SIZE && fscanf(file, "%99s", dictionary[count]) == 1) {
        toLowerCase(dictionary[count]); // Convert to lowercase
        count++;
    }

    fclose(file);
    return count; // Return number of words loaded
}

// Function to check the spelling of words in the provided text
void checkSpelling(const char *text, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    char word[MAX_WORD_LENGTH];
    int index = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        // If character is alphabetic, add it to the current word
        if (isalpha(text[i])) {
            word[index++] = tolower(text[i]);
        } else {
            // If no alphabetic character in word, continue
            if (index > 0) {
                word[index] = '\0'; // Null-terminate the current word
                if (!isWordInDictionary(word, dictionary, dictSize)) {
                    printf("Spelling error: %s\n", word);
                }
                index = 0; // Reset index for next word
            }
        }
    }

    // Check the last word if there is no punctuation at the end of the text
    if (index > 0) {
        word[index] = '\0';
        if (!isWordInDictionary(word, dictionary, dictSize)) {
            printf("Spelling error: %s\n", word);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }

    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictSize = loadDictionary(argv[1], dictionary);

    if (dictSize == -1) {
        return 1; // Error loading dictionary
    }

    FILE *textFile = fopen(argv[2], "r");
    if (!textFile) {
        printf("Error: Unable to open text file: %s\n", argv[2]);
        return 1;
    }

    char *buffer = NULL;
    size_t bufferSize = 0;

    while (getline(&buffer, &bufferSize, textFile) != -1) {
        checkSpelling(buffer, dictionary, dictSize);
    }

    free(buffer);
    fclose(textFile);
    return 0;
}