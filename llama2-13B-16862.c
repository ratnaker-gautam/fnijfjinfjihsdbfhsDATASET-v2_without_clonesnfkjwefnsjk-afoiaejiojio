//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_COUNT 100

// Structure to store a word and its frequency
typedef struct {
    char *word;
    int frequency;
} word_frequency;

// Function to count the frequency of each word in a given string
void count_words(char *text, word_frequency *frequencies) {
    char *token;
    int i = 0;

    while ((token = strtok(text, " ")) != NULL) {
        if (i < MAX_WORD_COUNT) {
            frequencies[i].word = token;
            frequencies[i].frequency = 1;
            i++;
        }
    }
}

// Function to print the most common words in a given string
void print_most_common_words(word_frequency *frequencies, int max_words) {
    int i = 0;
    int max_frequency = 0;

    while (i < max_words && frequencies[i].frequency > max_frequency) {
        printf("%s (%d)\n", frequencies[i].word, frequencies[i].frequency);
        i++;
    }
}

int main() {
    char text[MAX_LINE_LENGTH];
    word_frequency frequencies[MAX_WORD_COUNT];

    // Read input text from the user
    printf("Enter a sentence or phrase: ");
    fgets(text, MAX_LINE_LENGTH, stdin);

    // Count the frequency of each word in the text
    count_words(text, frequencies);

    // Print the most common words
    print_most_common_words(frequencies, MAX_WORD_COUNT / 2);

    return 0;
}