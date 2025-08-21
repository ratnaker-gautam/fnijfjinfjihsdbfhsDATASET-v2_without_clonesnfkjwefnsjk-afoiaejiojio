//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DICT_SIZE 1000  // Define the maximum number of dictionary words
#define WORD_SIZE 50    // Define the maximum word size
#define INPUT_SIZE 500  // Define maximum input size for the user sentence

// Structure to hold the dictionary words
typedef struct {
    char words[DICT_SIZE][WORD_SIZE];
    int count;  // Count of words in the dictionary
} Dictionary;

// Function to initialize the dictionary
void initDictionary(Dictionary *dict) {
    dict->count = 0;
}

// Function to add a word to the dictionary
void addWordToDictionary(Dictionary *dict, const char *word) {
    if (dict->count < DICT_SIZE) {
        strncpy(dict->words[dict->count], word, WORD_SIZE);
        dict->words[dict->count][WORD_SIZE - 1] = '\0';  // Ensure null termination
        dict->count++;
    }
}

// Function to load words from a file into the dictionary
void loadDictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Unable to open dictionary file.\n");
        exit(EXIT_FAILURE);
    }
    
    char word[WORD_SIZE];
    while (fscanf(file, "%49s", word) == 1) {
        addWordToDictionary(dict, word);
    }
    fclose(file);
}

// Function to check if a word exists in the dictionary
int isWordInDictionary(Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcasecmp(dict->words[i], word) == 0) {
            return 1;  // Word found
        }
    }
    return 0;  // Word not found
}

// Function to tokenize input sentence and check spelling
void checkSpelling(Dictionary *dict, const char *input) {
    char temp[INPUT_SIZE];
    strncpy(temp, input, INPUT_SIZE);
    temp[INPUT_SIZE - 1] = '\0';  // Ensure null termination

    // Tokenization using space as a delimiter
    char *token = strtok(temp, " ");
    while (token != NULL) {
        // Remove punctuation from the word
        char cleanedWord[WORD_SIZE];
        int j = 0;
        for (int i = 0; token[i] != '\0'; i++) {
            if (isalpha(token[i])) {
                cleanedWord[j++] = token[i];
            }
        }
        cleanedWord[j] = '\0';  // Null terminate cleaned word

        // Check for spelling
        if (!isWordInDictionary(dict, cleanedWord)) {
            printf("Misspelled word: %s\n", cleanedWord);
        }

        token = strtok(NULL, " ");
    }
}

// Main function demonstrating spell checking
int main() {
    Dictionary dict;
    initDictionary(&dict);

    // Load dictionary
    loadDictionary(&dict, "dictionary.txt");

    char input[INPUT_SIZE];
    printf("Enter a sentence for spell checking: ");
    fgets(input, INPUT_SIZE, stdin);
    
    // Remove trailing newline for correct processing
    input[strcspn(input, "\n")] = '\0';  

    // Perform spell checking
    checkSpelling(&dict, input);

    return 0;
}