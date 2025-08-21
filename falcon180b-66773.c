//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

typedef struct {
    WordCount *word_counts;
    int num_words;
} WordFrequency;

void initialize_word_counts(WordFrequency *word_frequency) {
    word_frequency->word_counts = (WordCount *)malloc(MAX_WORDS * sizeof(WordCount));
    memset(word_frequency->word_counts, 0, MAX_WORDS * sizeof(WordCount));
    word_frequency->num_words = 0;
}

void add_word(WordFrequency *word_frequency, char *word) {
    int i;
    for (i = 0; i < word_frequency->num_words; i++) {
        if (strcmp(word_frequency->word_counts[i].word, word) == 0) {
            word_frequency->word_counts[i].count++;
            return;
        }
    }
    if (word_frequency->num_words >= MAX_WORDS) {
        fprintf(stderr, "Error: Maximum number of words exceeded.\n");
        exit(1);
    }
    word_frequency->word_counts[word_frequency->num_words].word = strdup(word);
    word_frequency->word_counts[word_frequency->num_words].count = 1;
    word_frequency->num_words++;
}

void print_word_frequencies(WordFrequency *word_frequency) {
    int i;
    for (i = 0; i < word_frequency->num_words; i++) {
        printf("%s: %d\n", word_frequency->word_counts[i].word, word_frequency->word_counts[i].count);
    }
}

int main() {
    FILE *input_file;
    char *line = NULL;
    size_t line_capacity = 0;
    WordFrequency word_frequency;

    initialize_word_counts(&word_frequency);

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Unable to open input file.\n");
        exit(1);
    }

    while (getline(&line, &line_capacity, input_file)!= -1) {
        char *word_start = line;
        char *word_end;
        while ((word_end = strpbrk(word_start, " \t\r\n\f\v"))!= NULL) {
            *word_end = '\0';
            add_word(&word_frequency, word_start);
            word_start = word_end + 1;
        }
        add_word(&word_frequency, word_start);
    }

    fclose(input_file);

    print_word_frequencies(&word_frequency);

    return 0;
}