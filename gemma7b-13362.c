//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word **word_frequency_counter(char *text) {
    Word **words = malloc(MAX_WORDS * sizeof(Word));
    int i = 0;
    char *word = NULL;
    int frequency = 0;

    // Tokenize the text into words
    char *token = strtok(text, " ");
    while (token) {
        // Check if the word already exists
        int found = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(token, words[j]->word) == 0) {
                words[j]->frequency++;
                found = 1;
            }
        }

        // If the word does not exist, create it
        if (!found) {
            words[i] = malloc(sizeof(Word));
            words[i]->word = strdup(token);
            words[i]->frequency = 1;
            i++;
        }
        token = strtok(NULL, " ");
    }

    return words;
}

int main() {
    char *text = "This is a sample text for word frequency counting. The text contains many words, including the word 'the'.";
    Word **words = word_frequency_counter(text);

    // Print the words and their frequencies
    for (int i = 0; words[i]; i++) {
        printf("%s: %d\n", words[i]->word, words[i]->frequency);
    }

    return 0;
}