//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int is_valid_word(const char *word) {
    while (*word) {
        if (!isalpha(*word) && *word != '\'' && *word != '-') {
            return 0;
        }
        word++;
    }
    return 1;
}

int add_word(WordCount *wordCounts, int *size, const char *word) {
    for (int i = 0; i < *size; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return 0; // Word exists; incremented
        }
    }
    // New word; add it to the list
    if (*size < MAX_WORDS) {
        strcpy(wordCounts[*size].word, word);
        wordCounts[*size].count = 1;
        (*size)++;
        return 1; // New word added
    } else {
        fprintf(stderr, "Error: Maximum word limit reached.\n");
        return -1; // Error: max limit reached
    }
}

void parse_text(FILE *file, WordCount *wordCounts, int *size) {
    char word[MAX_WORD_LENGTH];
    char ch;
    int index = 0;

    while ((ch = fgetc(file)) != EOF) {
        if (isalpha(ch) || ch == '\'' || ch == '-') {
            word[index++] = ch; // Add character to word
        } else if (index > 0) {
            word[index] = '\0'; // Null-terminate the word
            to_lowercase(word);
            if (is_valid_word(word)) {
                add_word(wordCounts, size, word);
            }
            index = 0; // Reset index for the next word
        }
    }

    // Check if there's a word at the end after EOF
    if (index > 0) {
        word[index] = '\0';
        to_lowercase(word);
        if (is_valid_word(word)) {
            add_word(wordCounts, size, word);
        }
    }
}

void print_statistics(const WordCount *wordCounts, int size) {
    printf("%-20s %s\n", "Word", "Count");
    printf("-------------------- -----------\n");

    for (int i = 0; i < size; i++) {
        printf("%-20s %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    printf("-------------------- -----------\n");
    printf("Total unique words: %d\n", size);
}

int compare(const void *a, const void *b) {
    return ((WordCount *)b)->count - ((WordCount *)a)->count; // Descending order
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordCount wordCounts[MAX_WORDS];
    int size = 0;

    parse_text(file, wordCounts, &size);
    fclose(file);

    qsort(wordCounts, size, sizeof(WordCount), compare);
    print_statistics(wordCounts, size);

    return EXIT_SUCCESS;
}