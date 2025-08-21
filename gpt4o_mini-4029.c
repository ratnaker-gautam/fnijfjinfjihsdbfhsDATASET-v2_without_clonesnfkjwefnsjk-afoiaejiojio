//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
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

int is_valid_character(char ch) {
    return isalnum(ch) || ch == '\''; // Allow alphanumeric and apostrophes
}

void strip_invalid_characters(char *word) {
    char cleaned_word[MAX_WORD_LENGTH];
    int j = 0;
    for (int i = 0; word[i]; i++) {
        if (is_valid_character(word[i])) {
            cleaned_word[j++] = word[i];
        }
    }
    cleaned_word[j] = '\0';
    strcpy(word, cleaned_word);
}

int word_exists(WordCount *words, int total_words, const char *word) {
    for (int i = 0; i < total_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i; // Return index if found
        }
    }
    return -1; // Not found
}

void add_word(WordCount *words, int *total_words, const char *word) {
    int index = word_exists(words, *total_words, word);
    if (index == -1) {
        // New word, add it to the array
        strcpy(words[*total_words].word, word);
        words[*total_words].count = 1;
        (*total_words)++;
    } else {
        // Word exists, increment the count
        words[index].count++;
    }
}

void print_word_counts(WordCount *words, int total_words) {
    printf("Word Frequency:\n");
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void process_text(FILE *file) {
    WordCount word_counts[MAX_WORDS];
    int total_words = 0;
    char buffer[MAX_WORD_LENGTH];

    while (fscanf(file, "%99s", buffer) == 1) {
        strip_invalid_characters(buffer);
        if (strlen(buffer) > 0) {
            to_lowercase(buffer);
            add_word(word_counts, &total_words, buffer);
        }
    }

    print_word_counts(word_counts, total_words);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    process_text(file);
    fclose(file);
    return EXIT_SUCCESS;
}