//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define DICTIONARY_SIZE 10
#define MAX_INPUT_LENGTH 256

// Dictionary of allowed words (because who needs a real one!)
const char *dictionary[DICTIONARY_SIZE] = {
    "hello", "world", "cheese", "banana", "unicorn",
    "pizza", "octopus", "dragon", "fuzzy", "pickle"
};

// Function to check if a word is in the dictionary
int is_word_in_dictionary(const char *word) {
    for(int i = 0; i < DICTIONARY_SIZE; i++) {
        if(strcmp(word, dictionary[i]) == 0) {
            return 1; // Found the word, woohoo!
        }
    }
    return 0; // Word not found, oh no!
}

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// The great spell checker function
void spell_checker(const char *input) {
    char word[MAX_WORD_LENGTH];
    int j = 0; // Let's keep it simple with a j counter!

    for(int i = 0; ; i++) {
        // If it's a space or end of string, we process the word
        if(input[i] == ' ' || input[i] == '\0') {
            word[j] = '\0'; // Null-terminate the word
            if(j > 0) { // Ensure we have a word to check
                to_lowercase(word);
                if(is_word_in_dictionary(word)) {
                    printf("'%s' is like, totally cool!\n", word);
                } else {
                    printf("Oops! Did you mean '%s' or are you just making stuff up?\n", word);
                }
                j = 0; // Reset the j counter for the next word
            }
            if(input[i] == '\0') {
                break; // Exit if we hit the end of the string
            }
        } else {
            // Add a letter to the current word
            if(j < MAX_WORD_LENGTH - 1) {
                word[j] = input[i];
                j++;
            }
        }
    }
}

int main() {
    char user_input[MAX_INPUT_LENGTH];

    printf("Welcome to the Great Spell Checker!\n");
    printf("You can type anything ridiculous:\n");
    printf("Just don't be a boring potato!\n\n");

    // Get user input
    printf("Enter your text (max %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(user_input, sizeof(user_input), stdin);

    // Remove the newline character at the end
    user_input[strcspn(user_input, "\n")] = 0;

    // Call the spell checker on the user's input
    spell_checker(user_input);

    printf("\nThank you for playing with words! Stay cheesy!\n");

    return 0; // Ending with a bang!
}