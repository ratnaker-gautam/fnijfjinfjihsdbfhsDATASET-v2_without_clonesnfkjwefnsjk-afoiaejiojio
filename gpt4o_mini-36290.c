//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

// Function prototypes
void count_words_in_file(const char *filename, const char *keyword);
int is_word(const char *str);
int is_keyword(const char *word, const char *keyword);
void print_word_count(int total_words, int keyword_count, const char *keyword);

// Main function
int main(int argc, char *argv[]) {
    char *filename;
    char *keyword = NULL;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename> [keyword]\n", argv[0]);
        return EXIT_FAILURE;
    }

    filename = argv[1];
    if (argc == 3) {
        keyword = argv[2];
    }

    count_words_in_file(filename, keyword);

    return EXIT_SUCCESS;
}

// Function to count words in a file
void count_words_in_file(const char *filename, const char *keyword) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int total_words = 0;
    int keyword_count = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n\t\r");
        while (token != NULL) {
            if (is_word(token)) {
                total_words++;
                if (keyword && is_keyword(token, keyword)) {
                    keyword_count++;
                }
            }
            token = strtok(NULL, " \n\t\r");
        }
    }

    fclose(file);
    print_word_count(total_words, keyword_count, keyword);
}

// Function to check if a string is a valid word
int is_word(const char *str) {
    int length = strlen(str);
    if (length == 0) return 0;
    for (int i = 0; i < length; i++) {
        if (!isalpha(str[i])) return 0;
    }
    return 1;
}

// Function to check if a word matches the keyword
int is_keyword(const char *word, const char *keyword) {
    return strcmp(word, keyword) == 0;
}

// Function to print the results
void print_word_count(int total_words, int keyword_count, const char *keyword) {
    printf("Total words: %d\n", total_words);
    if (keyword) {
        printf("Occurrences of '%s': %d\n", keyword, keyword_count);
    }
}