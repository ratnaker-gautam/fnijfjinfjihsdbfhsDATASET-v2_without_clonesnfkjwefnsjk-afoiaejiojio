//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

// This is a spell checker, but it's not very good at it
// It's more of a "word-checker" than a "spell-checker"

// Function to check if a word is in the dictionary
int is_word_in_dict(char *word) {
    // This dictionary is hardcoded for now, maybe later we'll use a file
    if (strcmp(word, "cat") == 0) return 1;
    if (strcmp(word, "dog") == 0) return 1;
    if (strcmp(word, "house") == 0) return 1;
    if (strcmp(word, "car") == 0) return 1;
    return 0;
}

// Function to check the spelling of a word
int check_spelling(char *word) {
    // First, we'll check if the word is in the dictionary
    if (!is_word_in_dict(word)) {
        // If it's not in the dictionary, it must be misspelled!
        return 1;
    }

    // Now, we'll check each letter of the word and see if it's in the correct position
    for (int i = 0; i < strlen(word); i++) {
        if (word[i] != word[i + 1]) {
            // If any two letters are not in the correct position, it's misspelled!
            return 1;
        }
    }

    // If we made it this far, the word is spelled correctly!
    return 0;
}

int main() {
    // Let's test the spell checker!
    char word[] = "hello";
    if (check_spelling(word) == 1) {
        printf("Oops, you spelled 'hello' wrong! It should be 'hello'.");
    } else {
        printf("Good job, 'hello' is spelled correctly!\n");
    }

    word[0] = 'h';
    word[1] = 'e';
    word[2] = 'l';
    word[3] = 'l';
    word[4] = 'o';
    if (check_spelling(word) == 1) {
        printf("Oops, you spelled 'hello' wrong! It should be 'hello'.");
    } else {
        printf("Good job, 'hello' is spelled correctly!\n");
    }

    return 0;
}