//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int is_word_char(char ch) {
    return isalnum(ch) || ch == '\''; // Include alphanumeric characters and apostrophes.
}

void normalize_word(char* word) {
    // Convert to lowercase to maintain case insensitivity.
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

int find_word(const char* word, WordCount* words, int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(words[i].word, word) == 0)
            return i; // Return the index of the found word.
    }
    return -1; // Word not found.
}

void add_word(const char* word, WordCount* words, int* size) {
    int idx = find_word(word, words, *size);
    if (idx >= 0) {
        words[idx].count++; // Increment count if word exists.
    } else {
        strncpy(words[*size].word, word, MAX_WORD_LENGTH);
        words[*size].count = 1;
        (*size)++;
    }
}

void process_line(const char* line, WordCount* words, int* size) {
    char word[MAX_WORD_LENGTH];
    int word_index = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        if (is_word_char(line[i])) {
            word[word_index++] = line[i]; // Add character to the current word.
        } else {
            if (word_index > 0) {
                word[word_index] = '\0'; // Null-terminate the word.
                normalize_word(word);
                add_word(word, words, size); // Add completed word to structure.
                word_index = 0; // Reset for next word.
            }
        }
    }

    // Add the last word if the line didn't end with a delimiter.
    if (word_index > 0) {
        word[word_index] = '\0';
        normalize_word(word);
        add_word(word, words, size);
    }
}

void print_word_counts(WordCount* words, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char* filename = argv[1];
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordCount words[MAX_LINE_LENGTH];
    int size = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        process_line(line, words, &size);
    }

    fclose(file); // Close file after reading.

    // Print the results.
    printf("Word counts:\n");
    print_word_counts(words, size);

    return EXIT_SUCCESS; // Indicate successful execution.
}