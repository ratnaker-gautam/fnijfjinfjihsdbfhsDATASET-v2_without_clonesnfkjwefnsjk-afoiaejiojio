//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: distributed
// Distributed Word Frequency Counter in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to split a string into words
void split_string(char *str, char **words) {
    int i, j;
    char *word = strtok(str, " ");

    for (i = 0; word != NULL; i++) {
        words[i] = word;
        word = strtok(NULL, " ");
    }

    words[i] = NULL;
}

// Function to count the frequency of a word in a string
int count_word_frequency(char *str, char *word) {
    int count = 0;
    char *word_ptr = strstr(str, word);

    while (word_ptr != NULL) {
        count++;
        word_ptr = strstr(word_ptr + 1, word);
    }

    return count;
}

// Function to print the word frequency table
void print_word_frequency_table(char *str) {
    char **words;
    int i, j;

    // Split the string into words
    words = (char **)malloc(100 * sizeof(char *));
    split_string(str, words);

    // Count the frequency of each word
    for (i = 0; words[i] != NULL; i++) {
        int frequency = count_word_frequency(str, words[i]);
        printf("%s: %d\n", words[i], frequency);
    }

    // Free the memory allocated for the words
    free(words);
}

// Main function
int main() {
    char str[] = "The quick brown fox jumps over the lazy dog";
    print_word_frequency_table(str);
    return 0;
}