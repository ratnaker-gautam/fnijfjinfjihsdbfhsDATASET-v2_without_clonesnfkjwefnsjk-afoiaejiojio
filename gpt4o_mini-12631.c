//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

// Structure to hold word and its frequency
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

// Function to process the file and count word frequencies
void count_word_frequencies(FILE *file, WordFrequency *wf, int *word_count) {
    char word[MAX_WORD_LEN];
    *word_count = 0;
    
    while (fscanf(file, " %99s", word) == 1) { // Read words from file
        // Convert to lowercase to handle case sensitivity
        for (int i = 0; word[i]; i++) {
            word[i] = tolower(word[i]);
        }

        // Check if the word already exists in the list
        int found = 0;
        for (int i = 0; i < *word_count; i++) {
            if (strcmp(wf[i].word, word) == 0) {
                wf[i].count++;
                found = 1;
                break;
            }
        }

        // If not found, add it to the list
        if (!found && *word_count < MAX_WORDS) {
            strcpy(wf[*word_count].word, word);
            wf[*word_count].count = 1;
            (*word_count)++;
        }
    }
}

// Function to print the word frequencies
void print_frequencies(WordFrequency *wf, int word_count) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", wf[i].word, wf[i].count);
    }
}

int main(int argc, char *argv[]) {
    // Check if the file path is provided
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordFrequency wf[MAX_WORDS];
    int word_count;

    // Start counting the frequencies
    count_word_frequencies(file, wf, &word_count);

    // Print the results
    print_frequencies(wf, word_count);

    fclose(file); // Close the file
    return EXIT_SUCCESS; // Program executed successfully
}