//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1024

typedef struct WordEntry {
    char *word;
    int frequency;
} WordEntry;

WordEntry **word_frequency_counter(char *text) {
    WordEntry **entries = malloc(MAX_WORDS * sizeof(WordEntry *));

    // Pre-process the text (remove punctuation, convert to lowercase, etc.)

    char *words = strtok(text, " ");

    int i = 0;
    while (words) {
        WordEntry *entry = entries[i] = malloc(sizeof(WordEntry));
        entry->word = strdup(words);
        entry->frequency = 1;

        words = strtok(NULL, " ");
        i++;
    }

    // Calculate word frequency for each entry

    for (i = 0; entries[i]; i++) {
        entries[i]->frequency = calculate_word_frequency(entries[i]->word, text);
    }

    return entries;
}

int calculate_word_frequency(char *word, char *text) {
    int frequency = 0;
    char *ptr = text;

    while (ptr) {
        char *word_ptr = strstr(ptr, word);
        if (word_ptr) {
            frequency++;
        }
        ptr++;
    }

    return frequency;
}

int main() {
    char *text = "This is a sample text with many words. The quick brown fox jumps over the lazy dog.";

    WordEntry **entries = word_frequency_counter(text);

    for (int i = 0; entries[i]; i++) {
        printf("%s: %d\n", entries[i]->word, entries[i]->frequency);
    }

    return 0;
}