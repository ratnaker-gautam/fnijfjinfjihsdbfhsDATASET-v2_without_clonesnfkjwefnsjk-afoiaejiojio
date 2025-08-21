//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000
#define DICTIONARY_SIZE 5000

// Function prototypes
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]);
int check_word(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size);
void print_puzzle(const char *word);
void process_text_file(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dict_size);

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dict_size;

    printf("Welcome to the Enchanted Spell Checker!\n");
    printf("Loading the dictionary...\n");
    
    // Load the dictionary
    dict_size = load_dictionary("dictionary.txt", dictionary);
    if (dict_size < 0) {
        fprintf(stderr, "Failed to load dictionary. Please ensure 'dictionary.txt' exists.\n");
        return 1;
    }

    // Check the text file for spellings
    process_text_file("input.txt", dictionary, dict_size);

    printf("Spell checking completed seamlessly!\n");
    return 0;
}

int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open dictionary file");
        return -1;
    }

    int count = 0;
    while (fscanf(file, "%99s", dictionary[count]) == 1) {
        count++;
        if (count >= DICTIONARY_SIZE) break;
    }
    fclose(file);
    
    printf("Dictionary loaded with %d unique words.\n", count);
    return count;
}

int check_word(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

void print_puzzle(const char *word) {
    printf("** Puzzle Alert! **\n");
    printf("The word '%s' is unknown.\n", word);
    printf("Unscramble the following letters to form a word:\n");
    
    int length = strlen(word);
    char shuffled[MAX_WORD_LENGTH];
    strcpy(shuffled, word);

    // Shuffle the letters
    for (int i = length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = shuffled[i];
        shuffled[i] = shuffled[j];
        shuffled[j] = temp;
    }
    printf("Shuffled letters: %s\n", shuffled);
    printf("Can you guess the correct word? (Without hints, of course!)\n");
}

void process_text_file(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open text file");
        return;
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) == 1) {
        // Remove punctuation
        for (int i = 0; word[i]; i++) {
            if (ispunct(word[i])) {
                word[i] = '\0';
            }
        }
        
        // Check if the word is in the dictionary
        if (!check_word(word, dictionary, dict_size)) {
            print_puzzle(word);
        }
    }
    fclose(file);
}