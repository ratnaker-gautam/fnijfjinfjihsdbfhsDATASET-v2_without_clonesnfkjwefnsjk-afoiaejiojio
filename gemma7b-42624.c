//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct Word {
    char *word;
    int frequency;
} Word;

void word_frequency_counter(char *text) {
    Word **words = malloc(MAX_WORDS * sizeof(Word));
    int word_count = 0;

    // Tokenize the text into words
    char *token = strtok(text, " ");
    while (token) {
        int found = 0;
        for (int i = 0; i < word_count; i++) {
            if (strcmp(token, words[i]->word) == 0) {
                words[i]->frequency++;
                found = 1;
            }
        }

        if (!found) {
            words[word_count++] = malloc(sizeof(Word));
            words[word_count - 1]->word = strdup(token);
            words[word_count - 1]->frequency = 1;
        }
        token = strtok(NULL, " ");
    }

    // Print the word frequencies
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i]->word, words[i]->frequency);
    }

    // Free the memory
    for (int i = 0; i < word_count; i++) {
        free(words[i]->word);
        free(words[i]);
    }
    free(words);
}

int main() {
    char *text = "This is a sample text with many words. The words are repeated several times. Some words are unique. This text is for demonstration purposes only.";

    word_frequency_counter(text);

    return 0;
}