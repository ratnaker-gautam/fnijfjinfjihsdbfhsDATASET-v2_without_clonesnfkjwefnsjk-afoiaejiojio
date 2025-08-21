//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 256
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

typedef struct {
    WordCount *word_counts;
    int num_word_counts;
} WordFrequency;

void initialize_word_counts(WordFrequency *word_frequency) {
    word_frequency->word_counts = (WordCount *) malloc(MAX_TOKENS * sizeof(WordCount));
    word_frequency->num_word_counts = 0;
}

void add_word_to_count(WordFrequency *word_frequency, char *word) {
    WordCount *word_count = word_frequency->word_counts;
    int i;

    for (i = 0; i < word_frequency->num_word_counts; i++) {
        if (strcmp(word_count[i].word, word) == 0) {
            word_count[i].count++;
            return;
        }
    }

    if (word_frequency->num_word_counts == MAX_TOKENS) {
        printf("Error: too many unique words\n");
        exit(1);
    }

    word_count[word_frequency->num_word_counts].word = strdup(word);
    word_count[word_frequency->num_word_counts].count = 1;
    word_frequency->num_word_counts++;
}

void print_word_frequency(WordFrequency *word_frequency) {
    WordCount *word_count = word_frequency->word_counts;
    int i;

    for (i = 0; i < word_frequency->num_word_counts; i++) {
        printf("%s: %d\n", word_count[i].word, word_count[i].count);
    }
}

void process_line(char *line, WordFrequency *word_frequency) {
    char *word = strtok(line, " \t\n\r\f\v,.?!;:");
    while (word!= NULL) {
        add_word_to_count(word_frequency, word);
        word = strtok(NULL, " \t\n\r\f\v,.?!;:");
    }
}

int main(int argc, char **argv) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    WordFrequency word_frequency;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    initialize_word_counts(&word_frequency);

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        process_line(line, &word_frequency);
    }

    fclose(input_file);

    print_word_frequency(&word_frequency);

    free(word_frequency.word_counts);

    return 0;
}