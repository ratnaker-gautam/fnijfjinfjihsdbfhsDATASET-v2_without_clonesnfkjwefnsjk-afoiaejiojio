//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORDS 1000

// Structure to store word and its frequency
typedef struct {
    char *word;
    int frequency;
} word_frequency;

// Function to count the number of words in a given string
int count_words(char *str) {
    int word_count = 0;
    char *token;

    // Tokenize the input string
    while ((token = strtok(str, " ")) != NULL) {
        // Check if the token is a word
        if (isalpha(token[0])) {
            // Increment the word count
            word_count++;
        }
    }

    return word_count;
}

// Function to calculate the frequency of each word in a given string
void calculate_frequencies(char *str, word_frequency *frequencies) {
    int i = 0;
    char *token;

    // Tokenize the input string
    while ((token = strtok(str, " ")) != NULL) {
        // Check if the token is a word
        if (isalpha(token[0])) {
            // Increment the frequency of the word
            frequencies[i].frequency++;
        }
        i++;
    }
}

int main() {
    // Define the input string
    char str[] = "The quick brown fox jumps over the lazy dog";

    // Define the word frequencies
    word_frequency frequencies[MAX_WORDS];

    // Calculate the number of words in the input string
    int word_count = count_words(str);

    // Calculate the frequency of each word in the input string
    calculate_frequencies(str, frequencies);

    // Print the word frequencies
    for (int i = 0; i < word_count; i++) {
        printf("%d. %s (%d)\n", i + 1, frequencies[i].word, frequencies[i].frequency);
    }

    return 0;
}