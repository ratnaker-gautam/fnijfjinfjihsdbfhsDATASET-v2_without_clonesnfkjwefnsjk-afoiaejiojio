//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 32

// Declare the dictionary array
char *dictionary[] = {"the", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog"};

// Define the maximum size of the input text
#define MAX_TEXT_SIZE 1024

// Function to check if a word is in the dictionary
int is_in_dictionary(char *word) {
    // Convert the word to lowercase
    for (int i = 0; word[i] != '\0'; ++i) {
        word[i] = tolower(word[i]);
    }

    // Check if the word is in the dictionary
    for (int i = 0; i < sizeof(dictionary) / sizeof(char *); ++i) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1;
        }
    }

    // The word is not in the dictionary
    return 0;
}

// Function to check the spelling of a text
void check_spelling(char *text) {
    // Tokenize the text
    char *token = strtok(text, " ");

    // Iterate over the tokens
    while (token != NULL) {
        // Check if the token is a word
        if (strlen(token) > 0 && !isdigit(token[0])) {
            // Check if the word is in the dictionary
            if (!is_in_dictionary(token)) {
                // The word is not in the dictionary, so print it
                printf("The word '%s' is not in the dictionary.\n", token);
            }
        }

        // Get the next token
        token = strtok(NULL, " ");
    }
}

// Main function
int main() {
    // Get the input text from the user
    char text[MAX_TEXT_SIZE];
    printf("Enter the text to check the spelling of: ");
    fgets(text, MAX_TEXT_SIZE, stdin);

    // Check the spelling of the text
    check_spelling(text);

    return 0;
}