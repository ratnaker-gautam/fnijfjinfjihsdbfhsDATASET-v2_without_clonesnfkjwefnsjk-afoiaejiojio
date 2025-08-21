//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WORD_COUNT 10
#define LENGTH_ARRAY_SIZE 10

// Structure to store a word and its length
typedef struct {
    char *word;
    size_t length;
} word_t;

// Function to sort the words based on their lengths
void sort_words(word_t *words) {
    // Initialize the length array
    size_t length_array[LENGTH_ARRAY_SIZE];
    for (size_t i = 0; i < WORD_COUNT; i++) {
        length_array[i] = strlen(words[i].word);
    }

    // Sort the length array using insertion sort
    for (size_t i = 0; i < WORD_COUNT - 1; i++) {
        for (size_t j = i + 1; j < WORD_COUNT; j++) {
            if (length_array[i] > length_array[j]) {
                word_t temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

int main() {
    // Generate a list of words
    word_t words[WORD_COUNT] = {
        {"apple", 5},
        {"banana", 7},
        {"cherry", 6},
        {"date", 4},
        {"elephant", 9},
        {"fig", 3},
        {"grape", 5},
        {"kiwi", 5},
        {"lemon", 6}
    };

    // Sort the words based on their lengths
    sort_words(words);

    // Print the sorted list of words
    for (size_t i = 0; i < WORD_COUNT; i++) {
        printf("%s (%zu)\n", words[i].word, words[i].length);
    }

    return 0;
}