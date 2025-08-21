//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words in the dictionary
#define MAX_WORDS 10000

// Define the structure of a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Define the structure of the dictionary
typedef struct {
    Word words[MAX_WORDS];
    int size;
} Dictionary;

// Initialize the dictionary
Dictionary dictionary = {
    .size = 0
};

// Insert a word into the dictionary
void insert_word(char *word) {
    // Check if the word is already in the dictionary
    for (int i = 0; i < dictionary.size; i++) {
        if (strcmp(dictionary.words[i].word, word) == 0) {
            // If the word is already in the dictionary, increment its count
            dictionary.words[i].count++;
            return;
        }
    }

    // If the word is not in the dictionary, add it to the dictionary
    if (dictionary.size < MAX_WORDS) {
        strcpy(dictionary.words[dictionary.size].word, word);
        dictionary.words[dictionary.size].count = 1;
        dictionary.size++;
    }
}

// Read a text file and count the frequency of each word
void read_text_file(char *filename) {
    // Open the text file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return;
    }

    // Read the text file line by line
    char line[1000];
    while (fgets(line, sizeof(line), file)) {
        // Tokenize the line into words
        char *word = strtok(line, " ");
        while (word != NULL) {
            // Convert the word to lowercase
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Insert the word into the dictionary
            insert_word(word);

            // Get the next word
            word = strtok(NULL, " ");
        }
    }

    // Close the text file
    fclose(file);
}

// Print the dictionary
void print_dictionary() {
    for (int i = 0; i < dictionary.size; i++) {
        printf("%s: %d\n", dictionary.words[i].word, dictionary.words[i].count);
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a text file
    if (argc < 2) {
        printf("Usage: %s <text file>\n", argv[0]);
        return 1;
    }

    // Read the text file and count the frequency of each word
    read_text_file(argv[1]);

    // Print the dictionary
    print_dictionary();

    return 0;
}