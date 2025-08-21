//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000
#define MAX_LINE_LENGTH 256

// Function to read the dictionary into an array
int load_dictionary(const char *filename, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open dictionary file.\n");
        return 0;
    }

    int word_count = 0;
    while (fgets(dictionary[word_count], MAX_WORD_LENGTH, file) && word_count < DICTIONARY_SIZE) {
        dictionary[word_count][strcspn(dictionary[word_count], "\n")] = 0; // Strip newline
        word_count++;
    }
    
    fclose(file);
    return word_count;
}

// Function to check if a word exists in the dictionary
int is_word_in_dictionary(const char *word, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int dictionary_size) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to suggest corrections for a misspelled word
void suggest_corrections(const char *word, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int dictionary_size) {
    printf("Suggestions for \"%s\":\n", word);
    for (int i = 0; i < dictionary_size; i++) {
        // Check if the word is similar (one letter different)
        if (abs(strlen(dictionary[i]) - strlen(word)) <= 1) {
            int differences = 0;
            int len = (strlen(word) < strlen(dictionary[i])) ? strlen(word) : strlen(dictionary[i]);
            for (int j = 0; j < len; j++) {
                if (word[j] != dictionary[i][j]) {
                    differences++;
                }
            }
            differences += abs(strlen(word) - strlen(dictionary[i]));
            if (differences == 1) {
                printf("  - %s\n", dictionary[i]);
            }
        }
    }
}

// Function to spell check the input text and suggest corrections
void spell_check(const char *text, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int dictionary_size) {
    char word[MAX_WORD_LENGTH];
    const char *delimiter = " ,.!?;:\n";
    char *token = strtok(strdup(text), delimiter);

    while (token != NULL) {
        if (!is_word_in_dictionary(token, dictionary, dictionary_size)) {
            printf("Misspelled word: \"%s\"\n", token);
            suggest_corrections(token, dictionary, dictionary_size);
        }
        token = strtok(NULL, delimiter);
    }
}

// Main function to run the spell checker
int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictionary_size = load_dictionary("dictionary.txt", dictionary);

    if (dictionary_size == 0) {
        return 1; // Dictionary loading failed
    }

    char text[MAX_LINE_LENGTH];
    printf("Enter text to spell check (type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        if (fgets(text, MAX_LINE_LENGTH, stdin) != NULL) {
            if (strstr(text, "exit") != NULL) {
                break; // Exit the loop
            }
            spell_check(text, dictionary, dictionary_size);
        }
    }

    return 0;
}