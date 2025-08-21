//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_word_frequency(const void *a, const void *b) {
    const struct word_frequency *word_a = a;
    const struct word_frequency *word_b = b;

    return strcmp(word_a->word, word_b->word);
}

void print_word_frequency(struct word_frequency *word_frequency, int num_words) {
    qsort(word_frequency, num_words, sizeof(struct word_frequency), compare_word_frequency);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequency[i].word, word_frequency[i].frequency);
    }
}

int main() {
    FILE *input_file;
    char line[MAX_WORD_LENGTH];
    char *token;
    struct word_frequency word_frequency[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        token = strtok(line, " ");

        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(word_frequency[num_words].word, token);
            word_frequency[num_words].frequency = 1;

            num_words++;

            token = strtok(NULL, " ");
        }
    }

    fclose(input_file);

    print_word_frequency(word_frequency, num_words);

    return 0;
}