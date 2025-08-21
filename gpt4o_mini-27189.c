//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int word_exists(WordCount *words, int total_words, const char *word) {
    for (int i = 0; i < total_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i; // Return index if the word exists
        }
    }
    return -1; // Return -1 if the word does not exist
}

void add_word(WordCount *words, int *total_words, const char *word) {
    int index = word_exists(words, *total_words, word);
    if (index != -1) {
        words[index].count++; // Increment count if word exists
    } else {
        strcpy(words[*total_words].word, word);
        words[*total_words].count = 1; // Initialize new word count
        (*total_words)++;
    }
}

void process_text_file(const char *filename, WordCount *words, int *total_words) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", word) == 1) {
        to_lowercase(word); // Convert to lowercase
        add_word(words, total_words, word); // Add word to the counter
    }
    
    fclose(file);
}

void print_word_frequencies(WordCount *words, int total_words) {
    printf("\nWord Frequencies:\n");
    printf("------------------\n");
    for (int i = 0; i < total_words; i++) {
        printf("%-20s : %d\n", words[i].word, words[i].count);
    }
}

int compare(const void *a, const void *b) {
    return ((WordCount *)b)->count - ((WordCount *)a)->count; // Sort by frequency descending
}

void sort_word_frequencies(WordCount *words, int total_words) {
    qsort(words, total_words, sizeof(WordCount), compare);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WordCount words[MAX_WORDS];
    int total_words = 0;

    process_text_file(argv[1], words, &total_words); // Process the given file
    sort_word_frequencies(words, total_words); // Sort words by frequency
    print_word_frequencies(words, total_words); // Print the sorted frequencies

    return EXIT_SUCCESS;
}