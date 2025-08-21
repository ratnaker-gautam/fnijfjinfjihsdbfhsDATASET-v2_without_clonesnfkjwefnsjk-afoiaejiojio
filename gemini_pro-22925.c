//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Word {
    char *str;
    int count;
};

int compare_words(const void *a, const void *b) {
    struct Word *wa = (struct Word *)a;
    struct Word *wb = (struct Word *)b;

    return strcmp(wa->str, wb->str);
}

int main(void) {
    char *text = "This is a sample text for word counting. This text contains some common words like this, is, a, sample, text, for, word, counting, contains, some, common, words.";

    // Tokenize the text into words
    char *token = strtok(text, " ,.");
    struct Word *words = malloc(sizeof(struct Word));
    int word_count = 0;

    while (token != NULL) {
        struct Word *word = malloc(sizeof(struct Word));
        word->str = strdup(token);
        word->count = 1;

        // Check if the word is already in the list
        int found = 0;
        for (int i = 0; i < word_count; i++) {
            if (strcmp(word->str, words[i].str) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // If the word is not in the list, add it
        if (!found) {
            words = realloc(words, sizeof(struct Word) * (word_count + 1));
            words[word_count] = *word;
            word_count++;
        }

        // Get the next token
        token = strtok(NULL, " ,.");
    }

    // Sort the words alphabetically
    qsort(words, word_count, sizeof(struct Word), compare_words);

    // Print the words and their counts
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].str, words[i].count);
    }

    // Free the memory allocated for the words
    for (int i = 0; i < word_count; i++) {
        free(words[i].str);
    }
    free(words);

    return 0;
}