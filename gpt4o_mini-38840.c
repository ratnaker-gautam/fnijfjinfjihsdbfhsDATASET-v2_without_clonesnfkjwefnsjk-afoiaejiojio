//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_word_char(char c) {
    return isalnum(c) || c == '\'' || c == '-';
}

void add_or_update_word(WordCount *words, int *word_count, const char *word) {
    for (int i = 0; i < *word_count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (*word_count < MAX_WORDS) {
        strcpy(words[*word_count].word, word);
        words[*word_count].count = 1;
        (*word_count)++;
    }
}

void process_line(const char *line, WordCount *words, int *word_count) {
    char temp[MAX_LINE_LENGTH];
    int index = 0;

    for (int i = 0; line[i]; i++) {
        if (is_word_char(line[i])) {
            temp[index++] = line[i];
        } else if (index > 0) {
            temp[index] = '\0';
            to_lower_case(temp);
            add_or_update_word(words, word_count, temp);
            index = 0;
        }
    }

    // Handle the last word in the line
    if (index > 0) {
        temp[index] = '\0';
        to_lower_case(temp);
        add_or_update_word(words, word_count, temp);
    }
}

void print_word_counts(WordCount *words, int word_count) {
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int compare_word_counts(const void *a, const void *b) {
    const WordCount *wordCountA = (const WordCount *)a;
    const WordCount *wordCountB = (const WordCount *)b;
    return wordCountB->count - wordCountA->count; // Descending order
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    WordCount words[MAX_WORDS];
    int word_count = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        process_line(line, words, &word_count);
    }
    fclose(file);

    qsort(words, word_count, sizeof(WordCount), compare_word_counts);
    print_word_counts(words, word_count);

    return EXIT_SUCCESS;
}