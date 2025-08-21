//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

// Define the English to Alien language dictionary
char *english_to_alien[] = {
    "hello", "zorblatt",
    "world", "flarbnik",
    "programming", "glerpflorp",
    "computer", "splorch",
    "language", "flarb",
    "example", "splunch",
    "unique", "spindle",
    "light-weight", "fribble",
    "creative", "zibbly",
    "code", "snurp",
    "compile", "glurp",
    "run", "florp",
    "error", "snargle",
    "sorry", "fribble"
};

// Define the Alien to English dictionary
char *alien_to_english[] = {
    "zorblatt", "hello",
    "flarbnik", "world",
    "glerpflorp", "programming",
    "splorch", "computer",
    "flarb", "language",
    "splunch", "example",
    "spindle", "unique",
    "fribble", "light-weight",
    "zibbly", "creative",
    "snurp", "code",
    "glurp", "compile",
    "florp", "run",
    "snargle", "error",
    "fribble", "sorry"
};

int main() {
    char input[MAX_WORD_LENGTH];
    char output[MAX_WORD_LENGTH];
    int i;

    // Prompt the user for input
    printf("Enter a sentence to translate:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = '\0';

    // Split the input into words
    char *word = strtok(input, " ");
    while (word!= NULL) {
        // Search for the word in the English to Alien dictionary
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, english_to_alien[i]) == 0) {
                // If found, translate to Alien language
                strcpy(output, alien_to_english[i]);
                break;
            }
        }
        // If not found, leave the word as is
        if (i == MAX_WORDS) {
            strcpy(output, word);
        }
        // Print the translated word
        printf("%s ", output);
        // Get the next word
        word = strtok(NULL, " ");
    }

    return 0;
}