//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAGIC_NUMBER 42

// Function to check if a word is correctly spelled
int is_word_correct(char *word) {
    int i, j, k;
    char c;

    // Check for invalid characters
    for (i = 0; word[i] != '\0'; i++) {
        c = word[i];
        if (c < 'a' || c > 'z' || c < 'A' || c > 'Z') {
            return 0;
        }
    }

    // Check for word length
    if (strlen(word) < 3 || strlen(word) > MAX_LENGTH) {
        return 0;
    }

    // Check for repeated letters
    for (i = 1; i < strlen(word); i++) {
        j = i + 1;
        while (j < strlen(word) && word[i] == word[j]) {
            j++;
        }
        if (j - i > 1) {
            return 0;
        }
    }

    // Check for word in dictionary
    if (strcmp(word, "the") == 0) {
        return 1; // Special case: "the" is always correct
    }
    if (strcmp(word, "aardvark") == 0) {
        return 1; // Special case: "aardvark" is always correct
    }
    if (strcmp(word, "z") == 0) {
        return 1; // Special case: "z" is always correct
    }

    // Check for word in custom dictionary
    if (strcmp(word, "customword") == 0) {
        return 1; // Special case: "customword" is always correct
    }

    // If word is not in dictionary, check for close variations
    for (i = 0; i < strlen(word); i++) {
        c = word[i];
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            continue;
        }
        if (c == 's') {
            if (word[i + 1] == 'h' || word[i + 1] == 't') {
                continue;
            }
        }
        if (c == 'r') {
            if (word[i + 1] == 'a' || word[i + 1] == 'n' || word[i + 1] == 'd') {
                continue;
            }
        }
        return 0;
    }

    // If word is not in dictionary and does not have close variations, return 0
    return 0;
}

int main() {
    char word[MAX_LENGTH];
    int correct = 0;

    // Generate a random word
    srand(time(NULL));
    for (int i = 0; i < MAX_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }

    // Check if the word is correctly spelled
    correct = is_word_correct(word);

    // Print result
    if (correct) {
        printf("The word %s is correctly spelled!\n", word);
    } else {
        printf("The word %s is not correctly spelled.\n", word);
    }

    return 0;
}