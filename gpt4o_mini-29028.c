//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000
#define MAX_LINE_LENGTH 256

// Function to load the dictionary from a file into an array
int load_dictionary(const char* filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open dictionary file %s\n", filename);
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character
        dictionary[count][strcspn(dictionary[count], "\n")] = 0;
        count++;
    }

    fclose(file);
    return count;
}

// Function to check if a word is in the dictionary
bool check_word(const char* word, char dictionary[][MAX_WORD_LENGTH], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return true;
        }
    }
    return false;
}

// Function to split input text into words
void split_into_words(const char* text, char words[][MAX_WORD_LENGTH], int* count) {
    char temp[MAX_LINE_LENGTH];
    strncpy(temp, text, sizeof(temp));
    temp[sizeof(temp) - 1] = '\0'; // Ensure null termination

    *count = 0;
    char* token = strtok(temp, " \n");
    while (token != NULL) {
        strcpy(words[(*count)++], token);
        token = strtok(NULL, " \n");
    }
}

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    char input_text[MAX_LINE_LENGTH];
    int dict_size, word_count;

    // Load the dictionary
    dict_size = load_dictionary("dictionary.txt", dictionary);
    if (dict_size == -1) {
        return EXIT_FAILURE;
    }

    printf("Enter a line of text (type 'exit' to quit):\n");
    
    while (true) {
        printf("> ");
        fgets(input_text, sizeof(input_text), stdin);
        
        // Check for exit condition
        if (strcmp(input_text, "exit\n") == 0) {
            break;
        }

        // Split input into words
        split_into_words(input_text, words, &word_count);

        printf("Misspelled words:\n");
        bool found_misspellings = false;

        // Check each word against the dictionary
        for (int i = 0; i < word_count; i++) {
            if (!check_word(words[i], dictionary, dict_size)) {
                printf("%s\n", words[i]);
                found_misspellings = true;
            }
        }

        if (!found_misspellings) {
            printf("No misspelled words found!\n");
        }
    }

    printf("Spell checker exited.\n");
    return EXIT_SUCCESS;
}