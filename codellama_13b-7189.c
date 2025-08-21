//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: detailed
// Word Frequency Counter

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store word and frequency
struct word_freq {
    char word[256];
    int freq;
};

// Function to sort words by frequency in descending order
int compare_freq(const void *a, const void *b) {
    struct word_freq *w1 = (struct word_freq *)a;
    struct word_freq *w2 = (struct word_freq *)b;
    return w2->freq - w1->freq;
}

int main() {
    // Array of words
    char words[][256] = {"hello", "world", "hello", "goodbye", "hello"};

    // Number of words
    int n = sizeof(words) / sizeof(words[0]);

    // Create an array of structs to store word and frequency
    struct word_freq word_freqs[n];

    // Initialize frequency to 0 for all words
    for (int i = 0; i < n; i++) {
        word_freqs[i].freq = 0;
    }

    // Count frequency of each word
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                word_freqs[j].freq++;
            }
        }
    }

    // Sort words by frequency in descending order
    qsort(word_freqs, n, sizeof(struct word_freq), compare_freq);

    // Print frequency of each word
    for (int i = 0; i < n; i++) {
        printf("%s: %d\n", word_freqs[i].word, word_freqs[i].freq);
    }

    return 0;
}