//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: innovative
// Innovative C Word Frequency Counter
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store word and its frequency
struct word_freq {
    char *word;
    int frequency;
};

// Function to count the frequency of each word
void count_frequency(struct word_freq *word_freqs, int num_words) {
    for (int i = 0; i < num_words; i++) {
        // Initialize the frequency of each word to 0
        word_freqs[i].frequency = 0;
    }

    // Read a line of text from the input
    char line[100];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        // Tokenize the line into individual words
        char *word = strtok(line, " ");
        while (word != NULL) {
            // Find the word in the word_freqs array
            for (int i = 0; i < num_words; i++) {
                if (strcmp(word, word_freqs[i].word) == 0) {
                    // Increment the frequency of the word
                    word_freqs[i].frequency++;
                    break;
                }
            }
            // Get the next word
            word = strtok(NULL, " ");
        }
    }
}

// Function to print the frequency of each word
void print_frequency(struct word_freq *word_freqs, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_freqs[i].word, word_freqs[i].frequency);
    }
}

// Main function
int main() {
    // Initialize the word_freqs array with 100 elements
    struct word_freq word_freqs[100];
    int num_words = 100;

    // Read the words from the input and count their frequency
    count_frequency(word_freqs, num_words);

    // Print the frequency of each word
    print_frequency(word_freqs, num_words);

    return 0;
}