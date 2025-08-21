//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int is_word_char(char ch) {
    return isalnum(ch) || ch == '\''; // Allow alphanumeric and apostrophes
}

void add_word(WordFrequency *words, int *word_count, const char *new_word) {
    for (int i = 0; i < *word_count; i++) {
        if (strcmp(words[i].word, new_word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[*word_count].word, new_word);
    words[*word_count].count = 1;
    (*word_count)++;
}

void count_word_frequencies(FILE *file, WordFrequency *words, int *word_count) {
    char ch;
    char current_word[MAX_WORD_LENGTH];
    int index = 0;

    while ((ch = fgetc(file)) != EOF) {
        if (is_word_char(ch)) {
            current_word[index++] = ch;
        } else {
            if (index > 0) {
                current_word[index] = '\0';
                to_lowercase(current_word);
                add_word(words, word_count, current_word);
                index = 0;
            }
        }
    }
    if (index > 0) { // To capture the last word if not followed by a delimiter
        current_word[index] = '\0';
        to_lowercase(current_word);
        add_word(words, word_count, current_word);
    }
}

void print_word_frequencies(const WordFrequency *words, int word_count) {
    printf("Word Frequency Count:\n");
    printf("---------------------\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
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

    WordFrequency words[MAX_WORDS];
    int word_count = 0;

    count_word_frequencies(file, words, &word_count);
    fclose(file);

    print_word_frequencies(words, word_count);

    return EXIT_SUCCESS;
}