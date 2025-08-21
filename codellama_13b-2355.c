//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
#include <stdio.h>
#include <string.h>

#define MAX_WORD_LENGTH 32
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_t;

int main() {
    char input[MAX_WORD_LENGTH];
    word_t words[MAX_WORD_COUNT];
    int i, j, word_count = 0;

    // Initialize words array
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        words[i].count = 0;
        strcpy(words[i].word, "");
    }

    // Read input from user
    while (1) {
        printf("Enter a word: ");
        scanf("%s", input);
        if (strcmp(input, "quit") == 0) {
            break;
        }

        // Check if word already exists in words array
        for (i = 0; i < word_count; i++) {
            if (strcmp(words[i].word, input) == 0) {
                words[i].count++;
                break;
            }
        }

        // Add word to words array if it doesn't exist
        if (i == word_count) {
            strcpy(words[word_count].word, input);
            words[word_count].count = 1;
            word_count++;
        }
    }

    // Sort words by frequency
    for (i = 0; i < word_count; i++) {
        for (j = i + 1; j < word_count; j++) {
            if (words[i].count < words[j].count) {
                word_t temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print sorted words
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}