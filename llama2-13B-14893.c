//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

// Structure to hold the list of words
typedef struct word {
    char *word;
    int frequency;
} word_t;

// Function to sort the list of words based on frequency
void sort_words(word_t *words) {
    int i, j, temp;

    // Loop until the list is sorted
    for (i = 0; i < MAX_LENGTH; i++) {
        // Find the smallest frequency
        for (j = i + 1; j < MAX_LENGTH; j++) {
            if (words[j].frequency < words[i].frequency) {
                temp = words[i].frequency;
                words[i].frequency = words[j].frequency;
                words[j].frequency = temp;
                swap_words(words, i, j);
            }
        }
    }
}

// Function to swap two words in the list
void swap_words(word_t *words, int i, int j) {
    char temp = words[i].word;
    words[i].word = words[j].word;
    words[j].word = temp;
}

// Function to read the list of words from the user
word_t *read_words(int *num_words) {
    int i, j;
    word_t *words = malloc(MAX_LENGTH * sizeof(word_t));

    for (i = 0; i < MAX_LENGTH; i++) {
        // Read a word from the user
        printf("Enter a word: ");
        fgets(words[i].word, MAX_LENGTH, stdin);

        // Remove any trailing newlines
        words[i].word[strcspn(words[i].word, "\n")] = 0;

        // Increment the frequency of the word
        words[i].frequency = 1;
    }

    *num_words = i;

    return words;
}

int main() {
    int num_words;
    word_t *words = read_words(&num_words);

    sort_words(words);

    // Print the sorted list of words
    for (int i = 0; i < num_words; i++) {
        printf("%d. %s (%d)\n", i + 1, words[i].word, words[i].frequency);
    }

    free(words);

    return 0;
}