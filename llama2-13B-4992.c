//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3

// Structure to store information about a word
typedef struct {
    char *word;
    int length;
} word_t;

// Function to check if a word is a valid word
int is_valid_word(const char *word) {
    // Check if the word is not empty
    if (strlen(word) == 0) {
        return 0;
    }

    // Check if the word contains only alphanumeric characters
    for (int i = 0; word[i] != '\0'; i++) {
        if (!isalnum(word[i])) {
            return 0;
        }
    }

    return 1;
}

// Function to check if a sentence is grammatically correct
int is_grammatically_correct(const char *sentence) {
    // Tokenize the sentence into individual words
    char *words[10];
    int word_count = 0;
    tokenize(sentence, words, &word_count);

    // Check if all words are valid
    for (int i = 0; i < word_count; i++) {
        if (!is_valid_word(words[i])) {
            return 0;
        }
    }

    // Check if all words are separated by a space
    for (int i = 0; i < word_count - 1; i++) {
        if (words[i][strlen(words[i]) - 1] != ' ') {
            return 0;
        }
    }

    return 1;
}

// Function to tokenize a sentence into individual words
void tokenize(const char *sentence, char **words, int *word_count) {
    // Initialize the word array and word count
    *words = NULL;
    *word_count = 0;

    // Tokenize the sentence into individual words
    char *token = strtok(sentence, " ");
    while (token != NULL) {
        // Add the token to the word array
        (*words)[*word_count] = token;

        // Increment the word count
        (*word_count)++;

        // Get the next token
        token = strtok(NULL, " ");
    }
}

int main() {
    // Set the maximum sentence length and word length
    const int max_sentence_length = 100;
    const int max_word_length = 20;

    // Create a sentence to check
    char sentence[max_sentence_length];
    gets(sentence);

    // Check if the sentence is grammatically correct
    if (!is_grammatically_correct(sentence)) {
        printf("The sentence contains errors.\n");
    } else {
        printf("The sentence is grammatically correct.\n");
    }

    return 0;
}