//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void initialize_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].count = 0;
        memset(word_counts[i].word, 0, MAX_WORD_LEN);
    }
}

bool is_word_in_counts(const char *word, WordCount *word_counts, int total_words) {
    for (int i = 0; i < total_words; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            return true;
        }
    }
    return false;
}

int get_word_index(const char *word, WordCount *word_counts, int total_words) {
    for (int i = 0; i < total_words; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

void add_word(const char *word, WordCount *word_counts, int *total_words) {
    if (is_word_in_counts(word, word_counts, *total_words)) {
        int index = get_word_index(word, word_counts, *total_words);
        word_counts[index].count++;
    } else {
        strcpy(word_counts[*total_words].word, word);
        word_counts[*total_words].count = 1;
        (*total_words)++;
    }
}

void print_word_counts(WordCount *word_counts, int total_words) {
    printf("\nWord Frequency Count:\n");
    printf("%-20s Count\n", "Word");
    printf("-------------------------\n");
    for (int i = 0; i < total_words; i++) {
        printf("%-20s %d\n", word_counts[i].word, word_counts[i].count);
    }
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    WordCount word_counts[MAX_WORDS];
    int total_words = 0;
    char word[MAX_WORD_LEN];

    initialize_word_counts(word_counts);

    while (fscanf(file, "%99s", word) == 1) {
        to_lowercase(word); // Normalize to lowercase
        size_t len = strlen(word);

        // Clean up the word from punctuation
        if (len > 0 && (ispunct(word[0]) || ispunct(word[len - 1]))) {
            if (ispunct(word[0])) memmove(word, word + 1, len--);
            if (ispunct(word[len - 1])) word[len - 1] = '\0';
        }

        add_word(word, word_counts, &total_words);
    }

    fclose(file);
    print_word_counts(word_counts, total_words);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    process_file(argv[1]);

    return 0;
}