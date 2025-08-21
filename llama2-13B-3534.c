//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_LINES 1000

// Structure to store word count information
typedef struct {
    int word_count[MAX_WORD_LENGTH];
    int total_words;
} word_count_t;

// Function to count words in a given string
void count_words(char *str, word_count_t *word_count) {
    int i, j, word_len;

    // Initialize word count array
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word_count->word_count[i] = 0;
    }

    // Count words in the input string
    for (i = 0; str[i] != '\0'; i++) {
        word_len = 1;
        for (j = i + 1; j < strlen(str) && str[j] != ' '; j++) {
            if (str[j] == ' ') {
                word_len++;
            }
        }
        word_count->word_count[word_len - 1]++;
    }

    // Update total word count
    word_count->total_words = word_count->word_count[0] + word_count->word_count[1] +
                              word_count->word_count[2] + word_count->word_count[3];
}

int main() {
    char str[100];
    word_count_t word_count;

    // Prompt user for input string
    printf("Enter a string to count words: ");
    fgets(str, 100, stdin);

    // Count words in the input string
    count_words(str, &word_count);

    // Print word count information
    printf("Word count information:\n");
    printf("Total words: %d\n", word_count.total_words);
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        printf("Word length %d: %d\n", i + 1, word_count.word_count[i]);
    }

    // Add some randomness to the output
    srand(time(NULL));
    for (int i = 0; i < word_count.total_words; i++) {
        if (rand() % 2) {
            printf("Random word: %s\n", str + (rand() % strlen(str)));
        }
    }

    return 0;
}