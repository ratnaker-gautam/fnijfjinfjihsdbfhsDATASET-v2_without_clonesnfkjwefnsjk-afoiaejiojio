//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: safe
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

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int add_word(WordCount *words, int *word_count, const char *new_word) {
    for (int i = 0; i < *word_count; i++) {
        if (strcmp(words[i].word, new_word) == 0) {
            words[i].count++;
            return 0;
        }
    }

    if (*word_count < MAX_WORDS) {
        strncpy(words[*word_count].word, new_word, MAX_WORD_LENGTH);
        words[*word_count].word[MAX_WORD_LENGTH - 1] = '\0';  // Ensure null termination
        words[*word_count].count = 1;
        (*word_count)++;
        return 1;
    }
    return -1;  // Error: word list is full
}

void print_word_counts(const WordCount *words, int word_count) {
    printf("\nWord Frequency Count:\n");
    printf("----------------------\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void process_text(const char *text, WordCount *words, int *word_count) {
    char buffer[MAX_WORD_LENGTH];
    int buffer_index = 0;

    for (size_t i = 0; text[i] != '\0'; i++) {
        if (isalpha((unsigned char)text[i])) {
            buffer[buffer_index++] = text[i];
        } else if (buffer_index > 0) {
            buffer[buffer_index] = '\0';  // null-terminate the string
            to_lower_case(buffer);         // convert to lower case
            add_word(words, word_count, buffer);
            buffer_index = 0;             // reset buffer index
        }
    }

    // Check if there is a word left in the buffer
    if (buffer_index > 0) {
        buffer[buffer_index] = '\0';
        to_lower_case(buffer);
        add_word(words, word_count, buffer);
    }
}

int main() {
    WordCount words[MAX_WORDS];
    int word_count = 0;
    char *text = malloc(10000 * sizeof(char)); // allocate memory for input text

    if (text == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    printf("Enter your text (end with EOF or Ctrl+D):\n");
    size_t total_read = 0;
    ssize_t read;

    // Read text input until EOF
    while ((read = getline(&text, &total_read, stdin)) != -1) {
        process_text(text, words, &word_count);
    }

    print_word_counts(words, word_count);

    free(text); // Free the allocated memory
    return EXIT_SUCCESS;
}