//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 100

typedef struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int is_word_char(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c == '\'');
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
        words[*word_count].word[MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
        words[*word_count].count = 1;
        (*word_count)++;
        return 1;
    }
    return -1; // No space left for new words
}

void print_word_counts(const WordCount *words, int word_count) {
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void process_text_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    WordCount words[MAX_WORDS];
    int word_count = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        char current_word[MAX_WORD_LENGTH];
        int j = 0;

        for (int i = 0; line[i] != '\0'; i++) {
            if (is_word_char(line[i])) {
                current_word[j++] = line[i];
            } else {
                if (j > 0) {
                    current_word[j] = '\0';
                    to_lowercase(current_word);
                    add_word(words, &word_count, current_word);
                    j = 0; // Reset for next word
                }
            }
        }
        // In case the last word doesn't end with a delimiter
        if (j > 0) {
            current_word[j] = '\0';
            to_lowercase(current_word);
            add_word(words, &word_count, current_word);
        }
    }

    fclose(file);

    printf("Word counts in file '%s':\n", filename);
    print_word_counts(words, word_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_text_file(argv[1]);

    return EXIT_SUCCESS;
}