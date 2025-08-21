//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function to load words from the dictionary into an array
int load_dictionary(const char *filename, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file.\n");
        return -1;
    }

    int word_count = 0;
    while (fgets(dictionary[word_count], MAX_WORD_LENGTH, file) != NULL && word_count < DICTIONARY_SIZE) {
        // Remove newline character if present
        dictionary[word_count][strcspn(dictionary[word_count], "\n")] = 0;
        word_count++;
    }

    fclose(file);
    return word_count;
}

// Function to check if a word exists in the dictionary
int check_word(const char *word, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to read input text and perform spell checking
void spell_check(const char *input_text, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int dict_size) {
    char word[MAX_WORD_LENGTH];
    int word_index = 0;

    for (int i = 0; ; i++) {
        char c = input_text[i];
        
        if (c == ' ' || c == '\n' || c == '\0') {
            if (word_index > 0) {
                word[word_index] = '\0'; // Null terminate the word
                if (!check_word(word, dictionary, dict_size)) {
                    printf("Misspelled word: %s\n", word);
                }
                word_index = 0; // Reset for the next word
            }
            if (c == '\0') break; // End of input text
        } else {
            if (word_index < MAX_WORD_LENGTH - 1) {
                word[word_index++] = c; // Add character to the word
            }
        }
    }
}

// Function to get user input text
void get_user_input(char *input_text, int max_length) {
    printf("Enter text to check for spelling (Ctrl+D to end input):\n");
    if (fgets(input_text, max_length, stdin) == NULL) {
        fprintf(stderr, "Error reading input text.\n");
    }
}

// Main function to bring it all together
int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    char *dictionary_file = "dictionary.txt";
    int dict_size = load_dictionary(dictionary_file, dictionary);

    if (dict_size < 0) {
        return 1; // Exit on dictionary load error
    }

    char input_text[1000];
    get_user_input(input_text, sizeof(input_text));
    
    spell_check(input_text, dictionary, dict_size);
    
    return 0;
}