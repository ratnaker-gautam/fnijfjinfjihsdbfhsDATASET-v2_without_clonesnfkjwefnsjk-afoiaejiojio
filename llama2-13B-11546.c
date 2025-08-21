//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAGIC_NUMBER 42

// Function to check if a word is misspelled
int is_misspelled(char* word) {
    int i, j, k;
    int len = strlen(word);
    int diff = 0;
    char correct[len];

    // Initialize the correct word array
    for (i = 0; i < len; i++) {
        correct[i] = word[i];
    }

    // Check for single-letter typos
    for (i = 0; i < len; i++) {
        if (word[i] != correct[i]) {
            diff++;
        }
    }

    // Check for double-letter typos
    for (i = 0; i < len - 1; i++) {
        if (word[i] == correct[i] && word[i + 1] != correct[i + 1]) {
            diff++;
        }
    }

    // Check for triple-letter typos
    for (i = 0; i < len - 2; i++) {
        if (word[i] == correct[i] && word[i + 1] == correct[i + 1] && word[i + 2] != correct[i + 2]) {
            diff++;
        }
    }

    // Return the difference between the original and correct words
    return diff;
}

int main() {
    char word[50];
    int score = 0;

    // Ask the user for a word
    printf("Enter a word: ");
    fgets(word, 50, stdin);

    // Check if the word is misspelled
    score = is_misspelled(word);

    // Print the score
    printf("Your score is %d\n", score);

    return 0;
}