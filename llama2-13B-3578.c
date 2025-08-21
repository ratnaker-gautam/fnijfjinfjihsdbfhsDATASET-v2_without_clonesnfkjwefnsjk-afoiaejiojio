//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_NUMBER_OF_WORDS 100

// Structure to store word and its frequency
typedef struct {
    char *word;
    int frequency;
} word_frequency_t;

// Function to count the number of words in a given string
int count_words(const char *str) {
    int word_count = 0;
    char *word = strtok(str, " ");

    while (word != NULL) {
        word_count++;
        word = strtok(NULL, " ");
    }

    return word_count;
}

// Function to count the frequency of each word in a given string
void count_word_frequencies(const char *str, word_frequency_t *frequencies) {
    char *word = strtok(str, " ");
    int i = 0;

    while (word != NULL) {
        frequencies[i].word = word;
        frequencies[i].frequency = 1;
        i++;
        word = strtok(NULL, " ");
    }
}

// Function to print the top 5 most frequent words
void print_top_frequent_words(word_frequency_t frequencies[MAX_NUMBER_OF_WORDS]) {
    int i = 0;
    int max_frequency = 0;

    while (i < MAX_NUMBER_OF_WORDS && frequencies[i].frequency > max_frequency) {
        printf("%s (%d)\n", frequencies[i].word, frequencies[i].frequency);
        max_frequency = frequencies[i].frequency;
        i++;
    }
}

int main() {
    char str[] = "Hello World! How are you today? It's a beautiful day outside.";
    word_frequency_t frequencies[MAX_NUMBER_OF_WORDS];

    // Count the number of words in the input string
    int word_count = count_words(str);
    printf("Number of words: %d\n", word_count);

    // Count the frequency of each word in the input string
    count_word_frequencies(str, frequencies);

    // Print the top 5 most frequent words
    print_top_frequent_words(frequencies);

    return 0;
}