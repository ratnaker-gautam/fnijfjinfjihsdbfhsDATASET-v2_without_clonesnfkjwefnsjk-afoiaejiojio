//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int count;
} WordCount;

int main() {
    char *text = "This is a sample text to demonstrate the word frequency counter.";

    // Tokenize the text into words
    char *words[MAX_WORDS];
    int num_words = 0;
    char *word = strtok(text, " ");
    while (word != NULL && num_words < MAX_WORDS) {
        words[num_words++] = word;
        word = strtok(NULL, " ");
    }

    // Create a hash table to store the word counts
    WordCount word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));
    int num_unique_words = 0;
    for (int i = 0; i < num_words; i++) {
        int found = 0;
        for (int j = 0; j < num_unique_words; j++) {
            if (strcmp(words[i], word_counts[j].word) == 0) {
                word_counts[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(word_counts[num_unique_words].word, words[i]);
            word_counts[num_unique_words].count = 1;
            num_unique_words++;
        }
    }

    // Print the word frequencies
    printf("Word frequencies:\n");
    for (int i = 0; i < num_unique_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}