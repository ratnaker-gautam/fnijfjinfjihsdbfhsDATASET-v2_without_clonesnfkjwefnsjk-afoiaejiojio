//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define MAGIC_NUMBER 42

// Function to check if a word is a valid English word
int is_valid_english_word(const char* word) {
    int i, j;
    for (i = 0; word[i] != '\0'; i++) {
        if (word[i] >= 'a' && word[i] <= 'z') {
            // Check if the word contains only letters
            for (j = i + 1; j < strlen(word); j++) {
                if (word[j] >= 'a' && word[j] <= 'z') {
                    continue;
                } else {
                    break;
                }
            }
            if (j == strlen(word)) {
                return 1; // Word is valid
            }
        } else if (word[i] >= 'A' && word[i] <= 'Z') {
            // Check if the word contains only uppercase letters
            for (j = i + 1; j < strlen(word); j++) {
                if (word[j] >= 'A' && word[j] <= 'Z') {
                    continue;
                } else {
                    break;
                }
            }
            if (j == strlen(word)) {
                return 1; // Word is valid
            }
        } else {
            // Check if the word contains only digits
            for (j = i + 1; j < strlen(word); j++) {
                if (word[j] >= '0' && word[j] <= '9') {
                    continue;
                } else {
                    break;
                }
            }
            if (j == strlen(word)) {
                return 1; // Word is valid
            }
        }
    }
    return 0; // Word is not valid
}

// Function to check the spelling of a word
int check_spelling(const char* word) {
    int i, j, k, found = 0;
    char word_copy[strlen(word) + 1];
    strcpy(word_copy, word);

    // Check if the word is a valid English word
    if (!is_valid_english_word(word_copy)) {
        return 0;
    }

    // Check the spelling of the word
    for (i = 0; word_copy[i] != '\0'; i++) {
        if (word_copy[i] == 'a' || word_copy[i] == 'e' || word_copy[i] == 'i' ||
            word_copy[i] == 'o' || word_copy[i] == 'u') {
            // Check if the letter is followed by a silent 'e'
            if (i + 1 < strlen(word_copy) && word_copy[i + 1] == 'e' &&
                    word_copy[i + 2] == 'n' && word_copy[i + 3] == 'd') {
                found = 1;
                break;
            }
        } else if (word_copy[i] == 's' && i + 1 < strlen(word_copy) &&
                   word_copy[i + 1] == 'u' && word_copy[i + 2] == 'p' &&
                   word_copy[i + 3] == 'e') {
            found = 1;
            break;
        }
    }

    return found;
}

int main() {
    char word[100];
    int result;

    printf("Enter a word: ");
    fgets(word, 100, stdin);

    result = check_spelling(word);
    if (result == 1) {
        printf("The word is spelled correctly.\n");
    } else {
        printf("The word is misspelled. Please try again.\n");
    }

    return 0;
}