//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} WordFrequency;

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_frequencies(WordFrequency *frequencies, int num_words) {
    qsort(frequencies, num_words, sizeof(WordFrequency), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main() {
    FILE *input_file;
    char line[1000];
    char *token;
    int num_words = 0;
    WordFrequency frequencies[MAX_WORDS];

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        num_words = 0;

        token = strtok(line, ",.?!;:\"'");

        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                break;
            }

            frequencies[num_words].word = strdup(token);
            frequencies[num_words].count = 1;

            num_words++;

            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(input_file);

    print_word_frequencies(frequencies, num_words);

    return 0;
}