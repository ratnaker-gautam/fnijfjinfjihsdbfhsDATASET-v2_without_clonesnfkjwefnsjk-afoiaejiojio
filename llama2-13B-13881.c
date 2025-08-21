//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

// Function to check if a word is misspelled
int is_misspelled(const char* word) {
    int len = strlen(word);
    int i, j;
    int misspelled_count = 0;

    // Check for single letter typos
    for (i = 0; i < len; i++) {
        if (word[i] != word[i + 1]) {
            misspelled_count++;
        }
    }

    // Check for adjacent letter typos
    for (i = 0; i < len - 1; i++) {
        if (word[i] == word[i + 1]) {
            misspelled_count++;
        }
    }

    // Check for word length
    if (len < 3 || len > 10) {
        misspelled_count++;
    }

    return misspelled_count;
}

// Function to check if a word is a palindrome
int is_palindrome(const char* word) {
    int len = strlen(word);
    int i, j;

    // Check for mirrored word
    for (i = 0, j = len - 1; i < len / 2; i++, j--) {
        if (word[i] != word[j]) {
            break;
        }
    }

    return (i == j);
}

// Function to check if a word is a valid english word
int is_english_word(const char* word) {
    int len = strlen(word);
    int i;

    // Check for valid word length
    if (len < 3 || len > 10) {
        return 0;
    }

    // Check for valid word characters
    for (i = 0; i < len; i++) {
        if (!((word[i] >= 'a' && word[i] <= 'z') ||
              (word[i] >= 'A' && word[i] <= 'Z') ||
              (word[i] >= '0' && word[i] <= '9'))) {
            return 0;
        }
    }

    return 1;
}

int main() {
    // Set the magic number for the maximum number of misspellings allowed
    int max_misspellings = MAGIC_NUMBER;

    // Get the user input
    char user_input[1024];
    printf("Enter a word: ");
    fgets(user_input, 1024, stdin);

    // Check if the input is a valid english word
    if (!is_english_word(user_input)) {
        printf("Invalid english word. Try again.\n");
        return 1;
    }

    // Check if the input is a palindrome
    if (is_palindrome(user_input)) {
        printf("Palindrome detected! Good job!\n");
        return 0;
    }

    // Check for misspellings
    int misspellings = is_misspelled(user_input);
    if (misspellings > max_misspellings) {
        printf("Too many misspellings! Try again.\n");
        return 1;
    }

    // No misspellings found, print success message
    printf("No misspellings found! Good job!\n");

    return 0;
}