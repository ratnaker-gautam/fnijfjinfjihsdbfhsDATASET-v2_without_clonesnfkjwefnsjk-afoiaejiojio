//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Structure to hold the list of words
typedef struct word {
    char *word;
    size_t length;
} Word;

// Function to sort the list of words
void sort_words(Word *words, int count) {
    int i, j, min_idx;

    // Sort the list of words in ascending order
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                // Find the smallest word and swap it with the current word
                min_idx = i;
                while (min_idx > j) {
                    if (strcmp(words[min_idx - 1].word, words[min_idx].word) > 0) {
                        words[min_idx] = words[min_idx - 1];
                        min_idx--;
                    } else {
                        break;
                    }
                }
                words[min_idx] = words[j];
            }
        }
    }
}

int main() {
    Word words[] = {
        {"hello", 5},
        {"world", 4},
        {"abc", 3},
        {"def", 3},
        {"ghi", 3}
    };
    int count = sizeof(words) / sizeof(words[0]);

    // Sort the list of words
    sort_words(words, count);

    // Print the sorted list of words
    for (int i = 0; i < count; i++) {
        printf("%s\n", words[i].word);
    }

    return 0;
}