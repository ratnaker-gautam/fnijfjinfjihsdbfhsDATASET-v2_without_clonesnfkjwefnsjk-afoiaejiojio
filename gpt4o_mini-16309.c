//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1024
#define DICTIONARY_FILENAME "dictionary.txt"

// Function to convert a string to lowercase
void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to check if a word is in the dictionary
int is_word_in_dictionary(const char *word, FILE *dictionary) {
    char dict_word[MAX_WORD_LEN];

    while (fgets(dict_word, sizeof(dict_word), dictionary)) {
        // Remove newline character if it exists
        dict_word[strcspn(dict_word, "\n")] = 0;  
        if (strcmp(word, dict_word) == 0) {
            return 1; // Found the word
        }
    }
    return 0; // Word not found
}

// Function to check spelling in a given line of text
void check_spelling_in_line(const char *line, FILE *dictionary) {
    char word[MAX_WORD_LEN];
    int index = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        if (isalpha(line[i]) || line[i] == '\'') {
            word[index++] = line[i];
        } else {
            if (index > 0) {
                word[index] = '\0'; // Null-terminate the word
                to_lower_case(word);
                
                // Check if the word is in the dictionary
                rewind(dictionary);
                if (!is_word_in_dictionary(word, dictionary)) {
                    printf("Misspelled word: %s\n", word);
                }
                index = 0; // Reset index for the next word
            }
        }
    }

    // Handle the last word in the line
    if (index > 0) {
        word[index] = '\0';
        to_lower_case(word);

        rewind(dictionary);
        if (!is_word_in_dictionary(word, dictionary)) {
            printf("Misspelled word: %s\n", word);
        }
    }
}

// Main function to manage the spell checking process
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *dictionary = fopen(DICTIONARY_FILENAME, "r");
    if (!dictionary) {
        fprintf(stderr, "Could not open dictionary file: %s\n", DICTIONARY_FILENAME);
        return EXIT_FAILURE;
    }

    FILE *text_file = fopen(argv[1], "r");
    if (!text_file) {
        fprintf(stderr, "Could not open text file: %s\n", argv[1]);
        fclose(dictionary);
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), text_file)) {
        check_spelling_in_line(line, dictionary);
    }

    fclose(text_file);
    fclose(dictionary);
    
    return EXIT_SUCCESS;
}