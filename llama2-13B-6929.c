//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Structure to store word information
typedef struct {
    char *word;
    int len;
    int correct;
} word_t;

// Function to check if a word is misspelled
int is_misspelled(word_t *word) {
    int i, j;
    char c;

    // Check for repeated letters
    for (i = 0; i < word->len - 1; i++) {
        if (word->word[i] == word->word[i + 1]) {
            word->correct--;
        }
    }

    // Check for vowel placement
    for (i = 0; i < word->len; i++) {
        c = word->word[i];
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            if (i == 0 || word->word[i - 1] != 'q') {
                word->correct--;
            }
        }
    }

    // Check for consonant clustering
    for (i = 0; i < word->len - 1; i++) {
        if (word->word[i] == 's' || word->word[i] == 'z' || word->word[i] == 'x' ||
                word->word[i] == 'c' || word->word[i] == 'n' || word->word[i] == 't') {
            if (word->word[i + 1] == 'e' || word->word[i + 1] == 'r' ||
                    word->word[i + 1] == 'r' || word->word[i + 1] == 's') {
                word->correct--;
            }
        }
    }

    // Check for word length
    if (word->len > 8) {
        word->correct--;
    }

    return word->correct;
}

// Function to check the spelling of a word
int check_spelling(char *word) {
    word_t temp;
    temp.word = word;
    temp.len = strlen(word);
    temp.correct = 10;

    // Check the word for misspellings
    int result = is_misspelled(&temp);

    // Print the result
    if (result == 0) {
        printf("The word is spelled correctly.\n");
    } else {
        printf("The word contains %d misspellings.\n", result);
    }

    return result;
}

int main() {
    char word[50];

    // Ask the user for a word to check
    printf("Enter a word to check: ");
    fgets(word, 50, stdin);

    // Check the spelling of the word
    int result = check_spelling(word);

    // Print the result
    if (result == 0) {
        printf("The word is spelled correctly.\n");
    } else {
        printf("The word contains %d misspellings.\n", result);
    }

    return 0;
}