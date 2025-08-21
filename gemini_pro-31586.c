//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_LEN 100

typedef struct {
    char *word;
    int count;
} word_t;

int compare_words(const void *a, const void *b) {
    const word_t *wa = (const word_t *)a;
    const word_t *wb = (const word_t *)b;
    return strcmp(wa->word, wb->word);
}

int main() {
    char *text = "This is a sample text with a lot of repeated words to test the word frequency counter. The text contains some common words like 'the', 'of', 'and', and 'a'. It also contains some less common words like 'frequency', 'counter', and 'test'. Let's see how well the program can handle both common and less common words.";
    char *words[MAX_WORDS];
    int counts[MAX_WORDS];
    int num_words = 0;

    // Tokenize the text into words
    char *token = strtok(text, " \t\n.,!?;:()[]\"");
    while (token != NULL) {
        words[num_words] = token;
        counts[num_words] = 0;
        num_words++;
        token = strtok(NULL, " \t\n.,!?;:()[]\"");
    }

    // Count the frequency of each word
    for (int i = 0; i < num_words; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                counts[i]++;
                counts[j] = -1;  // Mark the duplicate word as -1
            }
        }
    }

    // Remove the duplicate words and sort the words by frequency
    int idx = 0;
    for (int i = 0; i < num_words; i++) {
        if (counts[i] != -1) {
            words[idx] = words[i];
            counts[idx] = counts[i];
            idx++;
        }
    }
    num_words = idx;
    qsort(words, num_words, sizeof(char *), compare_words);

    // Print the word frequencies
    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i], counts[i]);
    }

    // Clean up
    for (int i = 0; i < num_words; i++) {
        free(words[i]);
    }

    return 0;
}