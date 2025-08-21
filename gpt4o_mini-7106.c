//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    return strcmp((*(WordCount *)a).word, (*(WordCount *)b).word);
}

void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void add_word(WordCount *words, int *word_count, const char *new_word) {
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

void print_word_counts(WordCount *words, int word_count) {
    printf("\nWord Frequency Count:\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < word_count; i++) {
        printf("%-20s : %5d\n", words[i].word, words[i].count);
    }
    printf("-----------------------------------\n");
}

void count_words(FILE *file) {
    char buffer[1000];
    WordCount words[MAX_WORDS];
    int word_count = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *token = strtok(buffer, " \n\t.,;:?!()[]{}\"'");
        while (token != NULL) {
            to_lower(token);
            add_word(words, &word_count, token);
            token = strtok(NULL, " \n\t.,;:?!()[]{}\"'");
        }
    }
    
    // Sorting the words
    qsort(words, word_count, sizeof(WordCount), compare);
    print_word_counts(words, word_count);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("No input file provided. Reading from stdin...\n");
        count_words(stdin);
    } else {
        for (int i = 1; i < argc; i++) {
            printf("Processing file: %s\n", argv[i]);
            FILE *file = fopen(argv[i], "r");
            if (file == NULL) {
                perror("Error opening file");
                exit(EXIT_FAILURE);
            }
            count_words(file);
            fclose(file);
        }
    }
    return 0;
}