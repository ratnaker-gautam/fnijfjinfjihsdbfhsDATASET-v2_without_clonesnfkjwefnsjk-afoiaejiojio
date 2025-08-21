//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: retro
// Retro Word Count Tool v1.0
// (c) 1987-1988 by Your Name

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 20
#define MAX_LINES 100

// Structure to hold word count data
typedef struct {
    int word_count;
    char *word;
} word_count_t;

// Function to count words in a string
void count_words(char *str, word_count_t *word_counts) {
    int i, j;
    char *word;

    // Initialize word count array
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word_counts[i].word_count = 0;
    }

    // Split string into words
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ' || str[i] == '\t') {
            // Found a word boundary
            word = str + i;
            j = i - 1;
            while (j > 0 && str[j] == ' ') {
                j--;
            }
            word_counts[j].word_count++;
            word_counts[j].word = word;
        }
    }
}

// Main program
int main() {
    char str[MAX_LINES][MAX_WORD_LENGTH];
    word_count_t word_counts[MAX_WORD_LENGTH];
    int i, j;

    // Read input from user
    for (i = 0; i < MAX_LINES; i++) {
        printf("Line %d: ", i + 1);
        fgets(str[i], MAX_WORD_LENGTH, stdin);
    }

    // Count words in each line
    for (i = 0; i < MAX_LINES; i++) {
        count_words(str[i], word_counts);
    }

    // Print word count data
    for (j = 0; j < MAX_WORD_LENGTH; j++) {
        printf("%d occurrences of `%s` on line %d\n",
            word_counts[j].word_count, word_counts[j].word, j + 1);
    }

    return 0;
}