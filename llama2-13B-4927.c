//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Structure to store the word count data
typedef struct {
    int word_count[50]; // Array to store the word count for each word
    int total_words; // Total number of words in the input text
} word_count_t;

// Function to count the words in a given string
void word_count(char *str, word_count_t *word_count_data) {
    // Initialize the word count array with 0s
    for (int i = 0; i < 50; i++) {
        word_count_data->word_count[i] = 0;
    }

    // Split the input string into words using strtok()
    char *token = strtok(str, " ");
    while (token != NULL) {
        // Check if the token is not empty
        if (token[0] != '\0') {
            // Increment the word count for the current token
            word_count_data->word_count[token[0] - 'a']++;
        }

        // Get the next token
        token = strtok(NULL, " ");
    }

    // Calculate the total number of words
    word_count_data->total_words = strcspn(str, " ");
}

int main() {
    // Define the input text
    char text[] = "The quick brown fox jumps over the lazy dog";

    // Define the word count data structure
    word_count_t word_count_data;

    // Count the words in the input text
    word_count(text, &word_count_data);

    // Print the word count data
    printf("Word Count:\n");
    for (int i = 0; i < 50; i++) {
        printf("%c: %d\n", i + 'a', word_count_data.word_count[i]);
    }

    // Print the total number of words
    printf("Total Words: %d\n", word_count_data.total_words);

    return 0;
}