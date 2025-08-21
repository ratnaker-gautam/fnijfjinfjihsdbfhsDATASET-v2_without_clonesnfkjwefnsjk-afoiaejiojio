//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MIN_LENGTH 5

// Function to generate a random word
char *generate_word(void) {
    char word[MAX_LENGTH];
    int i, j;

    for (i = 0; i < MAX_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }

    return word;
}

// Function to check if the input string is a palindrome
int is_palindrome(char *str) {
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i] != str[j]) {
            return 0;
        }
    }

    return 1;
}

// Function to reverse a string
char *reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }

    return str;
}

int main() {
    char *word;
    int attempts = 0;

    // Generate a random word
    word = generate_word();

    // Display the word and its reverse
    printf("Original word: %s\n", word);
    printf("Reverse word: %s\n", reverse_string(word));

    // Check if the word is a palindrome
    if (is_palindrome(word)) {
        printf("The word is a palindrome!\n");
    } else {
        printf("The word is not a palindrome.\n");
    }

    // Generate a new word and repeat the process
    while (1) {
        attempts++;

        if (attempts % 2 == 0) {
            word = generate_word();
        } else {
            word = reverse_string(word);
        }

        // Check if the word is a palindrome
        if (is_palindrome(word)) {
            printf("The word is a palindrome after %d attempts!\n", attempts);
            break;
        }
    }

    return 0;
}