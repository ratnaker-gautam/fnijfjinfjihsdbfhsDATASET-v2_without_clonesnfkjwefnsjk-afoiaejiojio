//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function declarations
void load_dictionary(const char *filename, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int *word_count);
void to_lowercase(char *str);
int is_word_in_dictionary(const char *word, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int word_count);
void spell_check(const char *text, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int word_count);
void suggest_corrections(const char *wrong_word, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int word_count);

int main() {
    char dictionary[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count = 0;

    // Load the dictionary into memory
    load_dictionary("dictionary.txt", dictionary, &word_count);

    char text[MAX_WORD_LENGTH * 10]; // Dynamic text input storage
    printf("Enter text for spell checking (type 'exit' to finish):\n");
    while (1) {
        fgets(text, sizeof(text), stdin);
        // Remove the newline character at the end
        text[strcspn(text, "\n")] = 0;

        // Check for exit condition
        if (strcmp(text, "exit") == 0) {
            break;
        }

        // Perform spell checking
        spell_check(text, dictionary, word_count);
    }

    return 0;
}

// Load dictionary words from a specified text file
void load_dictionary(const char *filename, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int *word_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Couldn't open dictionary file");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*word_count], MAX_WORD_LENGTH, file) != NULL) {
        to_lowercase(dictionary[*word_count]);
        // Remove newline character if present
        dictionary[*word_count][strcspn(dictionary[*word_count], "\n")] = 0;
        (*word_count)++;
        if (*word_count >= MAX_WORDS) {
            break; // Avoid overflow
        }
    }
    fclose(file);
}

// Convert string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Check if a word is in the dictionary
int is_word_in_dictionary(const char *word, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Spell check function
void spell_check(const char *text, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    char *word = strtok(strdup(text), " ");
    int found = 0;

    while (word != NULL) {
        // Remove punctuation and convert to lowercase
        char cleaned_word[MAX_WORD_LENGTH];
        int index = 0;
        for (int i = 0; word[i]; i++) {
            if (isalpha((unsigned char) word[i])) {
                cleaned_word[index++] = tolower((unsigned char) word[i]);
            }
        }
        cleaned_word[index] = '\0';

        // Check if cleaned word is in the dictionary
        if (!is_word_in_dictionary(cleaned_word, dictionary, word_count)) {
            printf("Misspelled word: '%s'\n", cleaned_word);
            suggest_corrections(cleaned_word, dictionary, word_count);
            found = 1;
        }

        word = strtok(NULL, " ");
    }

    if (!found) {
        printf("No misspellings found.\n");
    }
}

// Suggest corrections for misspelled word
void suggest_corrections(const char *wrong_word, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    printf("Suggestions: ");

    for (int i = 0; i < word_count; i++) {
        if (strncmp(dictionary[i], wrong_word, 3) == 0) { // Basic suggestion logic
            printf("'%s' ", dictionary[i]);
        }
    }
    printf("\n");
}