//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: modular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure to store a single word and its frequency
typedef struct {
    char *word;
    int frequency;
} word_frequency_t;

// Function to count the frequency of each word in a given string
void count_word_frequencies(char *string, word_frequency_t *frequencies) {
    char *token;
    int i = 0;

    // Loop through each word in the string
    while ((token = strtok(string, " ")) != NULL) {
        // Check if the word is already in the frequency array
        int j = 0;
        while (j < i) {
            if (strcmp(token, frequencies[j].word) == 0) {
                // Increment the frequency of the word
                frequencies[j].frequency++;
                break;
            }
            j++;
        }

        // If the word is not in the frequency array, add it
        if (j >= i) {
            frequencies[i].word = token;
            frequencies[i].frequency = 1;
            i++;
        }
    }
}

// Function to print the frequency of each word
void print_word_frequencies(word_frequency_t *frequencies) {
    int i = 0;

    // Loop through each word in the frequency array
    while (i < i) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].frequency);
        i++;
    }
}

int main() {
    char string[] = "The quick brown fox jumps over the lazy dog";
    word_frequency_t frequencies[10];

    // Count the frequency of each word in the string
    count_word_frequencies(string, frequencies);

    // Print the frequency of each word
    print_word_frequencies(frequencies);

    return 0;
}