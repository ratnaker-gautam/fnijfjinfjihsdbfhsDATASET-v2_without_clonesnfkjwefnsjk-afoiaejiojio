//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} Word;

int compare_words(const void *a, const void *b) {
    Word *wa = (Word *)a;
    Word *wb = (Word *)b;
    return strcmp(wa->word, wb->word);
}

int main() {
    // Get the input text from the user.
    char *text = NULL;
    size_t text_len = 0;
    getline(&text, &text_len, stdin);

    // Tokenize the text into words.
    char *words[MAX_WORDS];
    int num_words = 0;
    char *token = strtok(text, " ,.-!?\n");
    while (token != NULL && num_words < MAX_WORDS) {
        words[num_words++] = token;
        token = strtok(NULL, " ,.-!?\n");
    }

    // Count the number of occurrences of each word.
    Word word_counts[MAX_WORDS];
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

    // Sort the words by their count in descending order.
    qsort(word_counts, num_words, sizeof(Word), compare_words);

    // Print the word counts.
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Free the allocated memory.
    free(text);
    for (int i = 0; i < num_words; i++) {
        free(word_counts[i].word);
    }

    return 0;
}