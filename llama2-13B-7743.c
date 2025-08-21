//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_LINES 100

// Structure to hold a word and its frequency
typedef struct word_frequency {
    char *word;
    int frequency;
} word_frequency;

// Function to count the number of words in a line
int count_words(char *line) {
    int word_count = 0;
    char *token = strtok(line, " ");
    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }
    return word_count;
}

// Function to count the frequency of each word in a line
void count_frequency(char *line, word_frequency *frequencies) {
    char *token = strtok(line, " ");
    int i = 0;
    while (token != NULL) {
        frequencies[i].word = token;
        frequencies[i].frequency = 1;
        i++;
        token = strtok(NULL, " ");
    }
}

// Function to print the top 5 most frequent words
void print_top_five(word_frequency *frequencies, int count) {
    int i = 0;
    for (i = 0; i < count; i++) {
        printf("%s (%d)\n", frequencies[i].word, frequencies[i].frequency);
    }
}

int main() {
    // Load the text file
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    // Count the number of words in the file
    int word_count = 0;
    char line[100];
    while (fgets(line, 100, file) != NULL) {
        word_count += count_words(line);
    }
    printf("Total words: %d\n", word_count);

    // Count the frequency of each word
    word_frequency frequencies[MAX_WORD_LENGTH];
    int i = 0;
    while (fgets(line, 100, file) != NULL) {
        count_frequency(line, frequencies);
        i++;
    }

    // Print the top 5 most frequent words
    print_top_five(frequencies, 5);

    // Close the file
    fclose(file);
    return 0;
}