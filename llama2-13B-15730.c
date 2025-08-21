//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 3

// Function to check if a word is a valid English word
int is_valid_english_word(const char *word) {
    int i, j;
    for (i = 0; word[i] != '\0'; i++) {
        if (word[i] == ' ') {
            // Check if the word has at least one space
            if (word[i + 1] == '\0') {
                return 0;
            }
            continue;
        }
        for (j = i + 1; word[j] != '\0'; j++) {
            if (word[j] == 'q' || word[j] == 'u' || word[j] == 'a' || word[j] == 'e') {
                // Check if the word contains any of the vowel sounds
                if (word[i] == word[j]) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

// Function to check the spelling of a word
int check_spelling(const char *word) {
    int i, j, k;
    char c;
    char correct[MAX_LENGTH];
    int correct_length = 0;

    // Check if the word is a valid English word
    if (!is_valid_english_word(word)) {
        return 0;
    }

    // Initialize the correct spelling array
    for (i = 0; i < MAX_LENGTH; i++) {
        correct[i] = word[i];
    }

    // Check each character in the word for correct spelling
    for (i = 0; word[i] != '\0'; i++) {
        c = word[i];
        for (j = 0; j < MAX_LENGTH; j++) {
            if (correct[j] == c) {
                correct_length = j + 1;
                break;
            }
        }
        if (j == MAX_LENGTH) {
            // If the character is not found in the correct spelling array,
            // mark it as incorrect
            correct[correct_length] = 'x';
        }
    }

    // Check if the word has any incorrect characters
    for (k = 0; k < correct_length; k++) {
        if (correct[k] == 'x') {
            return 0;
        }
    }

    return 1;
}

int main() {
    char word[MAX_LENGTH];
    printf("Enter a word to check the spelling: ");
    fgets(word, MAX_LENGTH, stdin);
    word[strcspn(word, "\n")] = '\0'; // Remove any newline characters

    if (check_spelling(word)) {
        printf("The word is spelled correctly.\n");
    } else {
        printf("The word contains spelling errors.\n");
    }

    return 0;
}