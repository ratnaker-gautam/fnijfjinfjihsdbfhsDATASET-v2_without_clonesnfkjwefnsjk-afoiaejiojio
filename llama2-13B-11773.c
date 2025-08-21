//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 50
#define MIN_LENGTH 3

// Structure to store the word and its score
typedef struct {
    char *word;
    int score;
} word_t;

// Function to check if the word is a valid word
int is_valid_word(char *word) {
    return (strlen(word) > MIN_LENGTH && strlen(word) < MAX_LENGTH) ? 1 : 0;
}

// Function to check if the word is a correct spelling
int is_correct_spelling(char *word) {
    return (strcmp(word, "correct") == 0) ? 1 : 0;
}

// Function to calculate the score for a word
int calculate_score(char *word) {
    int score = 0;

    // Check if the word is a valid word
    if (!is_valid_word(word)) {
        score = -1;
    } else {
        // Check if the word is a correct spelling
        if (!is_correct_spelling(word)) {
            score = -2;
        } else {
            // Calculate the score based on the length of the word
            score = strlen(word) * 2;
        }
    }

    return score;
}

// Function to print the score for a word
void print_score(char *word) {
    printf("The score for %s is %d\n", word, calculate_score(word));
}

int main() {
    // Define a list of words to check
    char words[] = "hello world correct incorrect short long";

    // Initialize the list of words to check
    int num_words = sizeof(words) / sizeof(words[0]);

    // Loop through the list of words and calculate their scores
    for (int i = 0; i < num_words; i++) {
        char *word = words + i;
        print_score(word);
    }

    return 0;
}