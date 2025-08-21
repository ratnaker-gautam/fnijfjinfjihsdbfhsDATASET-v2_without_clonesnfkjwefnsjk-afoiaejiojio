//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(void) {
    char line[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_WORD_COUNT];
    int i, j;
    int word_count = 0;
    int line_length;

    // Initialize the word counts to 0
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        word_counts[i].count = 0;
    }

    // Read lines from stdin and count words
    while (fgets(line, MAX_WORD_LENGTH, stdin) != NULL) {
        line_length = strlen(line);
        for (i = 0; i < line_length; i++) {
            if (line[i] == ' ' || line[i] == '\n') {
                word_counts[word_count].count++;
                word_count++;
            } else {
                word_counts[word_count].word[word_counts[word_count].count] = line[i];
            }
        }
    }

    // Sort the word counts by frequency
    for (i = 0; i < word_count; i++) {
        for (j = i + 1; j < word_count; j++) {
            if (word_counts[i].count < word_counts[j].count) {
                WordCount temp = word_counts[i];
                word_counts[i] = word_counts[j];
                word_counts[j] = temp;
            }
        }
    }

    // Print the top 10 most frequent words
    for (i = 0; i < 10; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}