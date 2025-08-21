//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words in the dictionary
#define MAX_DICTIONARY_SIZE 10000

// Create a structure to store a word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Create a dictionary of words and their frequencies
WordFrequency dictionary[MAX_DICTIONARY_SIZE];

// Initialize the dictionary
void initializeDictionary() {
    for (int i = 0; i < MAX_DICTIONARY_SIZE; i++) {
        strcpy(dictionary[i].word, "");
        dictionary[i].frequency = 0;
    }
}

// Add a word to the dictionary
void addWordToDictionary(char* word) {
    // Find the index of the word in the dictionary
    int index = -1;
    for (int i = 0; i < MAX_DICTIONARY_SIZE; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            index = i;
            break;
        }
    }

    // If the word is not in the dictionary, add it
    if (index == -1) {
        strcpy(dictionary[MAX_DICTIONARY_SIZE - 1].word, word);
        dictionary[MAX_DICTIONARY_SIZE - 1].frequency = 1;
    }
    // If the word is already in the dictionary, increment its frequency
    else {
        dictionary[index].frequency++;
    }
}

// Print the dictionary
void printDictionary() {
    for (int i = 0; i < MAX_DICTIONARY_SIZE; i++) {
        if (strcmp(dictionary[i].word, "") != 0) {
            printf("%s: %d\n", dictionary[i].word, dictionary[i].frequency);
        }
    }
}

// Get the next word from the input stream
char* getNextWord(FILE* fp) {
    // Allocate memory for the word
    char* word = malloc(MAX_WORD_LENGTH * sizeof(char));

    // Read the next word from the input stream
    int c = fgetc(fp);
    int i = 0;
    while (c != EOF && !isspace(c)) {
        word[i++] = c;
        c = fgetc(fp);
    }
    word[i] = '\0';

    // Return the word
    return word;
}

// Count the words in the input stream
void countWords(FILE* fp) {
    // Initialize the dictionary
    initializeDictionary();

    // Read the first word from the input stream
    char* word = getNextWord(fp);

    // While the word is not the end of the file
    while (strcmp(word, "") != 0) {
        // Add the word to the dictionary
        addWordToDictionary(word);

        // Read the next word from the input stream
        word = getNextWord(fp);
    }

    // Print the dictionary
    printDictionary();
}

int main() {
    // Open the input file
    FILE* fp = fopen("input.txt", "r");

    // Count the words in the input file
    countWords(fp);

    // Close the input file
    fclose(fp);

    return 0;
}