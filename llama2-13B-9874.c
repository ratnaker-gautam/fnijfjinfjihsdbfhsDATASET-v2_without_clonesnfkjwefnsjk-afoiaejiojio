//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAGIC_NUMBER 32

// Function to check if a word is a palindrome
int is_palindrome(const char *word) {
    size_t len = strlen(word);
    for (size_t i = 0; i < len; i++) {
        if (word[i] != word[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a word is a correct spelling
int is_correct(const char *word) {
    int count = 0;
    for (size_t i = 0; i < strlen(word); i++) {
        if (word[i] == 'e') {
            count++;
        } else if (word[i] == 'a') {
            count--;
        }
    }
    return count == MAGIC_NUMBER;
}

int main() {
    // Welcome message
    printf("Welcome to the Grateful Spell Checker!\n");

    // Get the user's input
    char word[100];
    printf("Enter a word to check: ");
    fgets(word, 100, stdin);

    // Check if the word is a palindrome
    if (is_palindrome(word)) {
        printf("Hooray! The word is a palindrome!\n");
    } else {
        // Check if the word is a correct spelling
        if (is_correct(word)) {
            printf("Yay! The word is a correct spelling!\n");
        } else {
            // If the word is not a palindrome and not a correct spelling, print a sad face
            printf("😔 The word is not a palindrome or a correct spelling :(");
        }
    }

    // Thank the user for using the program
    printf("Thanks for using the Grateful Spell Checker! 😊\n");

    return 0;
}