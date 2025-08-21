//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAGIC_WORD "curious"

int main() {
    char magic_found = 0;
    char current_word[MAX_LENGTH];
    char previous_word[MAX_LENGTH];
    int word_count = 0;

    // Print a curious message
    printf("Welcome to my curious program! \n");

    // Ask the user for input
    printf("Please enter a word: ");
    fgets(current_word, MAX_LENGTH, stdin);

    // Check if the user entered a word
    if (current_word[0] != '\0') {
        // Check if the word is the magic word
        if (strcmp(current_word, MAGIC_WORD) == 0) {
            magic_found = 1;
        }

        // Store the current word in the previous word array
        strcpy(previous_word, current_word);

        // Increment the word count
        word_count++;

        // Print the current word and the previous word
        printf("You entered: %s\nPrevious word: %s\n", current_word, previous_word);

        // Ask the user for more input
        printf("Please enter another word: ");
        fgets(current_word, MAX_LENGTH, stdin);
    }

    // Check if the magic word was found
    if (magic_found == 1) {
        printf("Congratulations! You found the magic word! \n");
    } else {
        printf("Sorry, the magic word was not found. \n");
    }

    return 0;
}