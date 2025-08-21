//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words in the input
#define MAX_WORDS 1000

// Create a struct to store the word and its count
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_pair;

// Create an array of word_count_pair structs to store the words and their counts
word_count_pair word_counts[MAX_WORDS];

// Get the next word from the input
char *get_next_word(FILE *fp) {
    static char word[MAX_WORD_LENGTH];
    int c;

    // Skip over any whitespace characters
    while ((c = fgetc(fp)) != EOF && isspace(c))
        ;

    // If we reached the end of the file, return NULL
    if (c == EOF)
        return NULL;

    // Read the word into the buffer
    int i = 0;
    while ((c = fgetc(fp)) != EOF && !isspace(c)) {
        word[i++] = c;
    }

    // Null-terminate the word
    word[i] = '\0';

    // Return the word
    return word;
}

// Count the words in the input
int count_words(FILE *fp) {
    int word_count = 0;
    char *word;

    // Get the next word from the input
    while ((word = get_next_word(fp)) != NULL) {
        // Check if the word is already in the array
        int i;
        for (i = 0; i < word_count; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                // If the word is already in the array, increment its count
                word_counts[i].count++;
                break;
            }
        }

        // If the word is not already in the array, add it to the array
        if (i == word_count) {
            strcpy(word_counts[word_count].word, word);
            word_counts[word_count].count = 1;
            word_count++;
        }
    }

    // Return the number of words in the input
    return word_count;
}

// Print the words and their counts
void print_words(int word_count) {
    int i;
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user specified a file name
    if (argc < 2) {
        printf("Usage: %s <file name>\n", argv[0]);
        exit(1);
    }

    // Open the file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Count the words in the file
    int word_count = count_words(fp);

    // Print the words and their counts
    print_words(word_count);

    // Close the file
    fclose(fp);

    return 0;
}