//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

// Structure to hold the list of words
typedef struct word {
    char *word;
    size_t length;
} Word;

// Function to sort the list of words
void sortWords(Word *words) {
    // Step 1: Compare the first two words
    Word *first = words;
    Word *second = words + 1;

    // Step 2: If the first word is greater than the second word,
    //          swap them and repeat the comparison
    while (first->length < second->length) {
        swapWords(first, second);
        first = words;
        second = words + 1;
    }

    // Step 3: Repeat the comparison for the remaining words
    for (size_t i = 1; i < (words + 1)->length; i++) {
        Word *current = words + i;
        if (current->length > first->length) {
            swapWords(first, current);
            first = words;
        }
    }
}

// Function to swap two words
void swapWords(Word *a, Word *b) {
    char *temp = a->word;
    a->word = b->word;
    b->word = temp;
}

int main() {
    // Define a list of words
    Word words[] = {
        {"apple", 5},
        {"banana", 6},
        {"cherry", 6},
        {"date", 4},
        {"elephant", 8},
        {"frog", 4},
        {"grape", 5},
        {"kiwi", 4},
        {"lemon", 5},
        {"mango", 5},
        {"orange", 6},
        {"peach", 5},
        {"pumpkin", 7},
        {"quince", 6},
        {"strawberry", 9}
    };

    // Sort the list of words
    sortWords(words);

    // Print the sorted list of words
    for (size_t i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        printf("%s %zu\n", words[i].word, words[i].length);
    }

    return 0;
}