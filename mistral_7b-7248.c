//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

bool is_alphanumeric(char c) {
    return (isalpha(c) || isdigit(c) || c == '_');
}

bool is_separator(char c) {
    return (isspace(c) || c == '\n' || c == '\t' || c == ',' || c == '.' || c == ':' || c == ';' || c == '!' || c == '?' || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}');
}

void split_word(const char *line, int line_length, Word *words, int *num_words) {
    int start = 0, i = 0;
    while (start < line_length) {
        while (!is_alphanumeric(line[start]) && start < line_length) {
            if (start > 0 && is_separator(line[start - 1])) {
                i++;
            }
            start++;
        }
        if (start >= line_length) {
            break;
        }
        int len = 1;
        while (is_alphanumeric(line[start + len])) {
            len++;
        }
        if (len > WORD_LENGTH - 1) {
            len = WORD_LENGTH - 1;
        }
        strncpy(words[i].word, line + start, len);
        words[i].word[len] = '\0';
        words[i].count = 1;
        start += len + 1;
        i++;
        *num_words = i;
    }
}

void increment_count(Word *words, int num_words, const char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    Word words[MAX_WORDS];
    int num_words = 0;
    char line[1024];
    size_t line_length = 0;

    while (getline(&line, sizeof(line), fp) != -1) {
        line_length = strlen(line);
        split_word(line, line_length, words, &num_words);
        for (int i = 0; i < num_words; i++) {
            increment_count(words, num_words, words[i].word);
        }
    }

    fclose(fp);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return EXIT_SUCCESS;
}