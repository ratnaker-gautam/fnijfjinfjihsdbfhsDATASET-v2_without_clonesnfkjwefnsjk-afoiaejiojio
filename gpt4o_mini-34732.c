//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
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

int add_word(WordCount *words, int *word_count, const char *word) {
    for (int i = 0; i < *word_count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return *word_count;
        }
    }

    // Word is new, add it to the array.
    if (*word_count < MAX_WORDS) {
        strcpy(words[*word_count].word, word);
        words[*word_count].count = 1;
        (*word_count)++;
        return *word_count;
    } else {
        printf("Max word limit reached (%d)\n", MAX_WORDS);
        return *word_count;
    }
}

void print_word_counts(WordCount *words, int word_count) {
    printf("\nWord Frequency Count:\n");
    printf("-----------------------\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int is_valid_char(char c) {
    return isalpha(c) || (c == '\'');
}

void process_text(FILE *file) {
    WordCount words[MAX_WORDS];
    int word_count = 0;
    char temp_word[MAX_WORD_LENGTH];
    int temp_index = 0;
    char c;

    while ((c = fgetc(file)) != EOF) {
        if (is_valid_char(c)) {
            temp_word[temp_index++] = c;
        } else {
            if (temp_index > 0) {
                temp_word[temp_index] = '\0'; // null-terminate the word
                to_lowercase(temp_word);
                add_word(words, &word_count, temp_word);
                temp_index = 0; // reset for the next word
            }
        }
    }
    
    // Check if there is a last word to add
    if (temp_index > 0) {
        temp_word[temp_index] = '\0';
        to_lowercase(temp_word);
        add_word(words, &word_count, temp_word);
    }

    print_word_counts(words, word_count);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    process_text(file);

    fclose(file);
    return EXIT_SUCCESS;
}