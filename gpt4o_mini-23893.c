//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LEN 100

// Structure to hold word and its frequency
typedef struct {
    char word[WORD_LEN];
    int count;
} WordFrequency;

// Function to compare two WordFrequency objects for sorting
int compare(const void *a, const void *b) {
    WordFrequency *wf1 = (WordFrequency *)a;
    WordFrequency *wf2 = (WordFrequency *)b;
    return wf2->count - wf1->count; // Sort in descending order of count
}

// Function to add a word to the frequency list
int add_word(WordFrequency *words, int *unique_count, const char *new_word) {
    for (int i = 0; i < *unique_count; i++) {
        if (strcmp(words[i].word, new_word) == 0) {
            words[i].count++;
            return 0; // Word already exists, updated count
        }
    }
    // New word, add it to the list
    strncpy(words[*unique_count].word, new_word, WORD_LEN);
    words[*unique_count].count = 1;
    (*unique_count)++;
    return 1; // A new word was added
}

// Function to read words from input file and count frequencies
int count_word_frequencies(const char *filename, WordFrequency *words) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return -1;
    }

    char buffer[WORD_LEN];
    int unique_count = 0;

    while (fscanf(file, "%99s", buffer) == 1) {
        // Remove punctuation and convert to lower case
        char clean_word[WORD_LEN];
        int j = 0;
        for (int i = 0; buffer[i]; i++) {
            if (isalnum((unsigned char) buffer[i])) {
                clean_word[j++] = tolower((unsigned char) buffer[i]);
            }
        }
        clean_word[j] = '\0';

        add_word(words, &unique_count, clean_word);
    }

    fclose(file);
    return unique_count; // Return count of unique words found
}

// Function to print word frequencies
void print_word_frequencies(const WordFrequency *words, int count) {
    printf("Word Frequencies:\n");
    printf("------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WordFrequency words[MAX_WORDS] = {0};

    int unique_count = count_word_frequencies(argv[1], words);
    if (unique_count < 0) {
        return EXIT_FAILURE; // Error reading file
    }

    // Sort words by frequency
    qsort(words, unique_count, sizeof(WordFrequency), compare);

    // Print sorted word frequencies
    print_word_frequencies(words, unique_count);

    return EXIT_SUCCESS;
}