//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10000

// Initialize the dictionary
char* dictionary[MAX_WORDS];
int dict_size = 0;

// Load the dictionary from a file
void load_dictionary(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening dictionary file");
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Remove the newline character from the end of the line
        line[strcspn(line, "\n")] = '\0';

        // Add the word to the dictionary
        dictionary[dict_size++] = strdup(line);
    }

    fclose(fp);
}

// Check if a word is in the dictionary
int is_in_dictionary(const char* word) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Spell check a piece of text
void spell_check(const char* text) {
    // Tokenize the text
    char* tokens = strtok(text, " ");
    while (tokens != NULL) {
        // Remove any punctuation from the token
        char* token = strtok(tokens, ",./;'[]<>?:!@#$%^&*()_-=+");

        // Convert the token to lowercase
        for (int i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        // Check if the token is in the dictionary
        if (!is_in_dictionary(token)) {
            printf("The word '%s' is not in the dictionary.\n", token);
        }

        // Get the next token
        tokens = strtok(NULL, " ");
    }
}

int main(int argc, char** argv) {
    // Load the dictionary
    load_dictionary("dictionary.txt");

    // Spell check the text
    spell_check("This is a piece of text to spell check.");

    return 0;
}