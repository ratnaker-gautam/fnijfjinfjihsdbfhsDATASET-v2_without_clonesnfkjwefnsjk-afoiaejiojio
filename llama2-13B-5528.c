//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_COUNT 100

// Function to generate a random word
char *generate_random_word(void) {
    char word[50];
    srand(time(NULL));
    int i, j;

    for (i = 0; i < 50; i++) {
        word[i] = 'a' + (rand() % 26);
    }

    return word;
}

// Function to check if a word is a palindrome
int is_palindrome(char *word) {
    int i, j;

    for (i = 0; i < strlen(word); i++) {
        if (word[i] != word[strlen(word) - i - 1]) {
            return 0;
        }
    }

    return 1;
}

int main(void) {
    char *words[MAX_WORD_COUNT];
    int i, j;

    // Generate random words
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        words[i] = generate_random_word();
    }

    // Check if words are palindromes
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        if (!is_palindrome(words[i])) {
            printf("Word %s is not a palindrome.\n", words[i]);
        }
    }

    // Print the palindromes
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        if (is_palindrome(words[i])) {
            printf("Palindrome: %s\n", words[i]);
        }
    }

    return 0;
}