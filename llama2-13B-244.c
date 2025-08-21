//LLAMA2-13B DATASET v1.0 Category: Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_INPUT 100
#define MAX_WORD_LENGTH 20

// Function to generate a random word
void generate_word(char *word) {
    int i, j, length = 0;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        length++;
        word[i] = 'a' + (rand() % 26);
    }
    word[length] = '\0';
}

// Function to check if a word is a palindrome
int is_palindrome(const char *word) {
    int i, j;
    for (i = 0; word[i] != '\0'; i++) {
        if (word[i] != word[j]) {
            return 0;
        }
        j++;
    }
    return 1;
}

int main() {
    char word[MAX_WORD_LENGTH];
    char *words[MAX_INPUT];
    int i, j, count = 0;

    // Generate a random word
    generate_word(word);

    // Print the generated word
    printf("Here's a random word: %s\n", word);

    // Ask the user for input
    printf("Enter up to %d words, or type 'quit' to stop:\n", MAX_INPUT);

    // Loop until the user enters 'quit'
    while (1) {
        // Read a word from the user
        printf("> ");
        fgets(words[count], MAX_WORD_LENGTH, stdin);

        // Check if the word is a palindrome
        if (is_palindrome(words[count])) {
            printf("Ooh, you're a palindrome master! %s\n", words[count]);
        } else {
            printf("Sorry, %s is not a palindrome.\n", words[count]);
        }

        // Increment the count
        count++;

        // Check if the user entered 'quit'
        if (strcmp(words[count], "quit") == 0) {
            break;
        }
    }

    // Print the number of palindromes found
    printf("Found %d palindromes.\n", count);

    return 0;
}