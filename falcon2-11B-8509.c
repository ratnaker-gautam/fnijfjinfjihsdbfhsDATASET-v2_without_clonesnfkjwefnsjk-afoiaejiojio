//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char* word;
    int count;
} WordFrequency;

WordFrequency word_frequency[MAX_WORDS];
int num_words;

void read_words(char* file_name) {
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", file_name);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char* word = strtok(line, " \t\n");
        while (word!= NULL) {
            num_words++;
            if (num_words == MAX_WORDS) {
                fprintf(stderr, "Error: Too many words in file %s\n", file_name);
                exit(1);
            }

            WordFrequency* freq = &word_frequency[num_words - 1];
            strcpy(freq->word, word);
            freq->count = 1;
            word = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
}

double compute_p_value(int num_occurrences, int total_words) {
    double p_value = pow(num_occurrences / total_words, 1.0 / (num_occurrences + 1));
    return p_value;
}

void print_word_frequencies() {
    printf("Word Frequency\n");
    printf("-----------------\n");
    for (int i = 0; i < num_words; i++) {
        WordFrequency* freq = &word_frequency[i];
        printf("%s: %d\n", freq->word, freq->count);
    }
}

bool is_spam(char* line) {
    char* word = strtok(line, " \t\n");
    while (word!= NULL) {
        for (int i = 0; i < num_words; i++) {
            WordFrequency* freq = &word_frequency[i];
            if (strcmp(word, freq->word) == 0) {
                int occurrences = freq->count + 1;
                double p_value = compute_p_value(occurrences, num_words);
                if (p_value < 0.05) {
                    return true;
                }
            }
        }
        word = strtok(NULL, " \t\n");
    }
    return false;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        exit(1);
    }

    read_words(argv[1]);
    print_word_frequencies();

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), stdin)) {
        if (is_spam(line)) {
            printf("SPAM\n");
        } else {
            printf("NOT SPAM\n");
        }
    }

    return 0;
}