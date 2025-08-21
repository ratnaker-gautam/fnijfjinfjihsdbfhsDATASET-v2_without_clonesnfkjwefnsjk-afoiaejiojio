//Falcon-180B DATASET v1.0 Category: File handling ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

typedef struct {
    char *word;
    int count;
} WordCount;

void initialize_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        word_counts[i].word = (char *)malloc(MAX_WORD_LENGTH * sizeof(char));
        word_counts[i].count = 0;
    }
}

void free_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        free(word_counts[i].word);
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char *filename = "input.txt";
    int num_words = 0;
    WordCount *word_counts = NULL;

    // Open input file
    input_file = fopen(filename, "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Count number of words
    rewind(input_file);
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            num_words++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }
    rewind(input_file);

    // Initialize word counts
    word_counts = (WordCount *)malloc(num_words * sizeof(WordCount));
    initialize_word_counts(word_counts, num_words);

    // Count word occurrences
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            int i = 0;
            while (i < num_words && strcmp(token, word_counts[i].word)!= 0) {
                i++;
            }
            if (i < num_words) {
                word_counts[i].count++;
            } else {
                num_words++;
                word_counts = (WordCount *)realloc(word_counts, num_words * sizeof(WordCount));
                word_counts[num_words - 1].word = strdup(token);
                word_counts[num_words - 1].count = 1;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Print word counts
    print_word_counts(word_counts, num_words);

    // Free memory and close file
    free_word_counts(word_counts, num_words);
    fclose(input_file);

    return 0;
}