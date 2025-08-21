//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_STR_LEN 1024
#define MAX_WORDS 100

// Define a struct to store a word and its frequency
typedef struct {
    char *word;
    int frequency;
} word_t;

// Define an array to store all the words and their frequencies
word_t words[MAX_WORDS];

// Function to tokenize a string into individual words
void tokenize(char *str) {
    char *token = strtok(str, " ");
    int i = 0;

    while (token != NULL && i < MAX_WORDS) {
        words[i].word = token;
        words[i].frequency = 1;
        token = strtok(NULL, " ");
        i++;
    }
}

// Function to print the most frequent words
void print_most_frequent(void) {
    int max_frequency = 0;
    char *max_word = NULL;

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > max_frequency) {
            max_frequency = words[i].frequency;
            max_word = words[i].word;
        }
    }

    printf("Most frequent words:\n");
    printf("1. %s (%d)\n", max_word, max_frequency);
}

int main(void) {
    char str[] = "The quick brown fox jumps over the lazy dog";

    // Tokenize the string into individual words
    tokenize(str);

    // Print the most frequent words
    print_most_frequent();

    return 0;
}