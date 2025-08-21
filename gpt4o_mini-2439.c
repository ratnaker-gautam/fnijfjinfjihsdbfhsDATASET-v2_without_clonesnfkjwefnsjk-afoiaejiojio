//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000
#define BUFFER_SIZE 256

// Function to load the dictionary
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open dictionary file");
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file)) {
        // Remove newline character
        dictionary[count][strcspn(dictionary[count], "\n")] = 0;
        count++;
        if (count >= DICTIONARY_SIZE) break;
    }

    fclose(file);
    return count;
}

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a word is in the dictionary
int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Found
        }
    }
    return 0; // Not found
}

// Function to split the input text into words
int split_text_into_words(const char *text, char words[][MAX_WORD_LENGTH]) {
    int count = 0;
    const char *delimiters = " ,.!?;:\n\r";
    char *token;
    char *buffer = strdup(text); // Duplicate text to avoid modifying the original

    token = strtok(buffer, delimiters);
    while (token) {
        strncpy(words[count], token, MAX_WORD_LENGTH);
        words[count][MAX_WORD_LENGTH - 1] = '\0'; // Ensuring null termination
        count++;
        token = strtok(NULL, delimiters);
        if (count >= DICTIONARY_SIZE) break; // Avoid overflow
    }

    free(buffer);
    return count;
}

// Main Spell Checker function
void spell_checker(const char *input_text, char dictionary[][MAX_WORD_LENGTH], int dict_count) {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int word_count = split_text_into_words(input_text, words);

    printf("Checking spelling...\n");
    for (int i = 0; i < word_count; i++) {
        char word[MAX_WORD_LENGTH];
        strncpy(word, words[i], MAX_WORD_LENGTH);
        to_lowercase(word); // Normalize the word to lowercase

        if (!is_word_in_dictionary(word, dictionary, dict_count)) {
            printf("Misspelled: %s\n", words[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <input_text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dict_count = load_dictionary(argv[1], dictionary);
    if (dict_count < 0) return EXIT_FAILURE;

    FILE *input_file = fopen(argv[2], "r");
    if (!input_file) {
        perror("Could not open input text file");
        return EXIT_FAILURE;
    }

    char input_text[BUFFER_SIZE];
    fread(input_text, sizeof(char), BUFFER_SIZE - 1, input_file);
    input_text[BUFFER_SIZE - 1] = '\0'; // Ensure null termination
    fclose(input_file);

    spell_checker(input_text, dictionary, dict_count);
    
    return EXIT_SUCCESS;
}