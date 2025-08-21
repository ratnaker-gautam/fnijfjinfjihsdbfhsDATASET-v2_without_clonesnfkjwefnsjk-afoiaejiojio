//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct Word {
    char *word;
    int frequency;
} Word;

void word_frequency_counter(char *text) {
    Word words[MAX_WORDS];
    int i = 0;
    int word_count = 0;

    // Tokenize the text
    char *token = strtok(text, " ");

    // Create words and store their frequency
    while (token) {
        int found = 0;
        for (int j = 0; j < word_count; j++) {
            if (strcmp(token, words[j].word) == 0) {
                words[j].frequency++;
                found = 1;
            }
        }

        if (!found) {
            words[word_count].word = strdup(token);
            words[word_count].frequency = 1;
            word_count++;
        }
        token = strtok(NULL, " ");
    }

    // Print the words and their frequency
    for (int j = 0; j < word_count; j++) {
        printf("%s: %d\n", words[j].word, words[j].frequency);
    }
}

int main() {
    char text[] = "This is a sample text. The text contains many words. Some words are repeated. I love to write code.";

    word_frequency_counter(text);

    return 0;
}