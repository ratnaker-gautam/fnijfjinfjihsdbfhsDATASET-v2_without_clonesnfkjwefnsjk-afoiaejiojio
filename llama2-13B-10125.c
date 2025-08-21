//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_LINES 100

// Structure to store word count information
typedef struct {
    int word_count;
    char *word;
} word_count_t;

// Function to count words in a line
void count_words(char *line, word_count_t *word_counts) {
    char *token;
    int i = 0;

    // Tokenize the line into individual words
    while ((token = strtok(line, " ")) != NULL) {
        // Check if the token is a word or not
        if (isalpha(token[0])) {
            // Add the word to the word count list
            word_counts[i].word = token;
            word_counts[i].word_count += 1;
        }
        i++;
    }
}

// Function to count words in a file
int count_words_in_file(char *file_name) {
    FILE *file = fopen(file_name, "r");
    char line[100];
    word_count_t word_counts[MAX_LINES];

    // Initialize the word count array
    for (int i = 0; i < MAX_LINES; i++) {
        word_counts[i].word_count = 0;
    }

    // Read lines from the file
    while (fgets(line, 100, file)) {
        // Count words in the line
        count_words(line, word_counts);
    }

    // Print the word count information
    for (int i = 0; i < MAX_LINES; i++) {
        printf("%d: %s\n", i + 1, word_counts[i].word);
    }

    return 0;
}

int main() {
    char file_name[] = "example.txt";

    // Count words in the file
    count_words_in_file(file_name);

    return 0;
}