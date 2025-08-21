//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100000

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    struct word_frequency *word_a = (struct word_frequency *)a;
    struct word_frequency *word_b = (struct word_frequency *)b;

    return strcmp(word_a->word, word_b->word);
}

void read_file(FILE *file, struct word_frequency *words, int *num_words) {
    char line[1024];
    char *word = NULL;
    size_t line_length = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        line_length = strlen(line);

        while ((word = strtok(line, ",.!?;:\"'"))!= NULL) {
            if (*num_words >= MAX_WORDS) {
                fprintf(stderr, "Error: Maximum number of words exceeded.\n");
                exit(1);
            }

            int word_length = strlen(word);

            if (word_length > MAX_WORD_LENGTH) {
                fprintf(stderr, "Error: Word length exceeds maximum limit.\n");
                exit(1);
            }

            strcpy(words[*num_words].word, word);
            words[*num_words].frequency = 1;
            (*num_words)++;
        }
    }
}

void sort_words(struct word_frequency *words, int num_words) {
    qsort(words, num_words, sizeof(struct word_frequency), compare_words);
}

void print_word_frequencies(struct word_frequency *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file.\n");
        exit(1);
    }

    int num_words = 0;
    struct word_frequency words[MAX_WORDS];

    read_file(file, words, &num_words);
    sort_words(words, num_words);
    print_word_frequencies(words, num_words);

    fclose(file);
    return 0;
}