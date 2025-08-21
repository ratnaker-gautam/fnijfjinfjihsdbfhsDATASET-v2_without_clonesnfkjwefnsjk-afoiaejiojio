//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the word and its count
typedef struct word_count {
    char *word;
    int count;
} word_count;

// Function to compare two word_count structs by their word
int compare_word_count(const void *a, const void *b) {
    const word_count *wc1 = (const word_count *)a;
    const word_count *wc2 = (const word_count *)b;

    return strcmp(wc1->word, wc2->word);
}

// Function to count the occurrences of each word in a string
word_count *count_words(const char *str) {
    // Allocate memory for the word_count array
    size_t word_count_size = 100;
    word_count *word_counts = malloc(word_count_size * sizeof(word_count));
    if (word_counts == NULL) {
        perror("malloc");
        return NULL;
    }

    // Initialize the word_count array
    for (size_t i = 0; i < word_count_size; i++) {
        word_counts[i].word = NULL;
        word_counts[i].count = 0;
    }

    // Tokenize the string into words
    char *word = strtok(strdup(str), " ");
    size_t word_index = 0;

    while (word != NULL) {
        // Check if the word is already in the word_count array
        size_t found_index = -1;
        for (size_t i = 0; i < word_index; i++) {
            if (strcmp(word_counts[i].word, word) == 0) {
                found_index = i;
                break;
            }
        }

        // If the word is not in the word_count array, add it
        if (found_index == -1) {
            if (word_index == word_count_size) {
                // Reallocate memory for the word_count array
                word_count_size *= 2;
                word_counts = realloc(word_counts, word_count_size * sizeof(word_count));
                if (word_counts == NULL) {
                    perror("realloc");
                    return NULL;
                }

                // Initialize the new elements of the word_count array
                for (size_t i = word_index; i < word_count_size; i++) {
                    word_counts[i].word = NULL;
                    word_counts[i].count = 0;
                }
            }

            word_counts[word_index].word = strdup(word);
            word_counts[word_index].count = 1;
            word_index++;
        }
        // If the word is already in the word_count array, increment its count
        else {
            word_counts[found_index].count++;
        }

        // Get the next word
        word = strtok(NULL, " ");
    }

    // Sort the word_count array by word
    qsort(word_counts, word_index, sizeof(word_count), compare_word_count);

    // Return the word_count array
    return word_counts;
}

// Function to print the word_count array
void print_word_counts(const word_count *word_counts, size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

// Main function
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <string>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Count the occurrences of each word in the string
    word_count *word_counts = count_words(argv[1]);
    if (word_counts == NULL) {
        return EXIT_FAILURE;
    }

    // Print the word_count array
    print_word_counts(word_counts, word_counts[0].count);

    // Free the memory allocated for the word_count array
    for (size_t i = 0; i < word_counts[0].count; i++) {
        free(word_counts[i].word);
    }
    free(word_counts);

    return EXIT_SUCCESS;
}