//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_delimiter(char c) {
    return isspace(c) || ispunct(c);
}

void add_word(WordCount *words, int *word_count, const char *new_word) {
    for (int i = 0; i < *word_count; i++) {
        if (strcmp(words[i].word, new_word) == 0) {
            words[i].count++;
            return;
        }
    }
    // New word
    strcpy(words[*word_count].word, new_word);
    words[*word_count].count = 1;
    (*word_count)++;
}

void sort_words(WordCount *words, int word_count) {
    for (int i = 0; i < word_count - 1; i++) {
        for (int j = i + 1; j < word_count; j++) {
            if (words[i].count < words[j].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            } else if (words[i].count == words[j].count) {
                if (strcmp(words[i].word, words[j].word) > 0) {
                    WordCount temp = words[i];
                    words[i] = words[j];
                    words[j] = temp;
                }
            }
        }
    }
}

int main() {
    WordCount words[MAX_WORDS];
    int word_count = 0;
    char line[1024];

    printf("Enter text (Ctrl+D to end input):\n");

    while (fgets(line, sizeof(line), stdin)) {
        char *token = strtok(line, " ");
        while (token) {
            // Remove delimiters and convert to lowercase
            char cleaned_word[MAX_WORD_LENGTH];
            int idx = 0;
            for (int i = 0; token[i]; i++) {
                if (!is_delimiter(token[i])) {
                    cleaned_word[idx++] = token[i];
                }
            }
            cleaned_word[idx] = '\0';
            to_lowercase(cleaned_word);
            if (strlen(cleaned_word) > 0) {
                add_word(words, &word_count, cleaned_word);
            }
            token = strtok(NULL, " ");
        }
    }

    sort_words(words, word_count);

    printf("\nWord Frequency Count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}