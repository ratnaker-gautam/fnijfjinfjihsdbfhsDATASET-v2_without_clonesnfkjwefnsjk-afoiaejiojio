//Code Llama-13B DATASET v1.0 Category: Spell checking ; Style: Ada Lovelace
// Spell Checking Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICTIONARY_SIZE 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool valid;
} Dictionary;

int main() {
    Dictionary dictionary[MAX_DICTIONARY_SIZE];
    char input[MAX_WORD_LENGTH];
    int num_words;
    int i, j;

    // Initialize the dictionary
    for (i = 0; i < MAX_DICTIONARY_SIZE; i++) {
        dictionary[i].valid = false;
    }

    // Read the input
    while (scanf("%s", input) != EOF) {
        // Check if the word is in the dictionary
        for (i = 0; i < MAX_DICTIONARY_SIZE; i++) {
            if (strcmp(input, dictionary[i].word) == 0) {
                // Word is in the dictionary
                dictionary[i].valid = true;
                break;
            }
        }
        if (i == MAX_DICTIONARY_SIZE) {
            // Word is not in the dictionary
            dictionary[i].valid = false;
        }
    }

    // Print the output
    for (i = 0; i < MAX_DICTIONARY_SIZE; i++) {
        if (!dictionary[i].valid) {
            printf("%s\n", dictionary[i].word);
        }
    }

    return 0;
}