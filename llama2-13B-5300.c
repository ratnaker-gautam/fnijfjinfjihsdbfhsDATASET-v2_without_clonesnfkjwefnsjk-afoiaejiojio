//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a struct to hold the word and its corrected version
typedef struct {
    char word[100];
    char correct[100];
} word_t;

// Define a function to check if a word is misspelled
int is_misspelled(word_t *word) {
    // Check if the word is empty
    if (strlen(word->word) == 0) {
        return 0;
    }

    // Check if the word is already correct
    if (strcmp(word->word, word->correct) == 0) {
        return 0;
    }

    // Check if the word is a palindrome
    if (is_palindrome(word->word)) {
        return 0;
    }

    // Check if the word has any repeated letters
    for (int i = 0; i < strlen(word->word); i++) {
        if (word->word[i] == word->word[i + 1]) {
            return 1;
        }
    }

    // Check if the word has any invalid characters
    for (int i = 0; i < strlen(word->word); i++) {
        if (!isalnum(word->word[i])) {
            return 1;
        }
    }

    // If the word is not misspelled, return 0
    return 0;
}

// Define a function to check if a word is a palindrome
int is_palindrome(char *word) {
    int left = 0, right = strlen(word) - 1;
    while (left < right) {
        if (word[left] != word[right]) {
            break;
        }
        left++;
        right--;
    }
    return left == right;
}

// Define a function to correct a word
void correct_word(word_t *word) {
    // Check if the word is already correct
    if (strcmp(word->word, word->correct) == 0) {
        return;
    }

    // Check if the word has any repeated letters
    for (int i = 0; i < strlen(word->word); i++) {
        if (word->word[i] == word->word[i + 1]) {
            word->correct[i] = word->word[i + 1];
            word->word[i + 1] = word->word[i];
        }
    }

    // Check if the word has any invalid characters
    for (int i = 0; i < strlen(word->word); i++) {
        if (!isalnum(word->word[i])) {
            word->correct[i] = tolower(word->word[i]);
        }
    }
}

// Define the main function
int main() {
    // Create an array of words to check
    word_t words[5] = {{".", "."}, {"cat", "bat"}, {"dog", "log"}, {"run", "fun"}, {"tree", "see"}};

    // Iterate over the array of words
    for (int i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        // Check if the word is misspelled
        if (is_misspelled(&words[i])) {
            // Correct the word
            correct_word(&words[i]);
            printf("Corrected word: %s\n", words[i].correct);
        } else {
            printf("Word is already correct: %s\n", words[i].word);
        }
    }

    return 0;
}