//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} word_count_pair;

int compare_word_count_pairs(const void *a, const void *b) {
    const word_count_pair *p1 = (const word_count_pair *)a;
    const word_count_pair *p2 = (const word_count_pair *)b;
    return p2->count - p1->count;
}

int main() {
    // Read the input text from stdin.
    char *input_text = NULL;
    size_t input_text_length = 0;
    getline(&input_text, &input_text_length, stdin);

    // Tokenize the input text into words.
    char *words[MAX_WORDS];
    int num_words = 0;
    char *token = strtok(input_text, " ");
    while (token != NULL) {
        if (num_words == MAX_WORDS) {
            fprintf(stderr, "Error: Too many words in input text.\n");
            return EXIT_FAILURE;
        }
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }

    // Count the frequency of each word.
    word_count_pair word_counts[MAX_WORDS];
    for (int i = 0; i < num_words; i++) {
        int found = 0;
        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[i], word_counts[j].word) == 0) {
                word_counts[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            word_counts[num_words].word = words[i];
            word_counts[num_words].count = 1;
            num_words++;
        }
    }

    // Sort the word counts in descending order of frequency.
    qsort(word_counts, num_words, sizeof(word_count_pair), compare_word_count_pairs);

    // Print the word counts to stdout.
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Free the allocated memory.
    free(input_text);
    for (int i = 0; i < num_words; i++) {
        free(words[i]);
    }

    return EXIT_SUCCESS;
}