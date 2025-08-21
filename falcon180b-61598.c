//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compare_words(const void *a, const void *b) {
    WordFrequency *word_a = (WordFrequency *)a;
    WordFrequency *word_b = (WordFrequency *)b;

    return strcmp(word_a->word, word_b->word);
}

int main() {
    FILE *input_file;
    char line[1024];
    char *word;
    WordFrequency word_frequencies[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        word = strtok(line, ",.!?;:\"'");

        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }

            int word_length = strlen(word);

            if (word_length > MAX_WORD_LENGTH) {
                printf("Error: Word too long.\n");
                exit(1);
            }

            strcpy(word_frequencies[num_words].word, word);
            word_frequencies[num_words].count = 1;

            num_words++;

            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(input_file);

    qsort(word_frequencies, num_words, sizeof(WordFrequency), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].count);
    }

    return 0;
}