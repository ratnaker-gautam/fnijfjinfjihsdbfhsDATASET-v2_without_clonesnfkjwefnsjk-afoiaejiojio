//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: active
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 100

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word **words = NULL;

void analyze_text(char *text) {
    char *words_array[MAX_WORDS];
    char **tokens = NULL;
    int i = 0, word_count = 0, frequency = 0;
    Word *new_word = NULL;

    // Tokenize the text
    tokens = strtok(text, " ");

    // Create an array of words
    while (tokens[i] != NULL) {
        words_array[word_count++] = strdup(tokens[i]);
    }

    // Analyze each word
    for (i = 0; i < word_count; i++) {
        new_word = malloc(sizeof(Word));
        new_word->word = strdup(words_array[i]);
        new_word->frequency = 0;

        // Increment the frequency of each word
        for (frequency = 0; words[frequency] != NULL; frequency++) {
            if (strcmp(new_word->word, words[frequency]->word) == 0) {
                words[frequency]->frequency++;
                break;
            }
        }

        // If the word is new, add it to the array
        if (words[frequency] == NULL) {
            words = realloc(words, (frequency + 1) * sizeof(Word));
            words[frequency] = new_word;
        }
    }
}

int main() {
    char text[] = "This is a sample text with many words. Some words are repeated several times, while others are only used once.";

    analyze_text(text);

    // Print the words and their frequencies
    for (int i = 0; words[i] != NULL; i++) {
        printf("%s: %d\n", words[i]->word, words[i]->frequency);
    }

    return 0;
}