//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void read_file(FILE *file, char *data) {
    int c;
    int index = 0;

    while ((c = fgetc(file))!= EOF) {
        data[index] = tolower(c);
        index++;
    }

    data[index] = '\0';
}

void tokenize(char *data, WordFrequency *word_frequencies, int num_words) {
    char *token;
    int i = 0;

    token = strtok(data, ",.?!;:");

    while (token!= NULL && i < num_words) {
        strcpy(word_frequencies[i].word, token);
        i++;

        token = strtok(NULL, ",.?!;:");
    }
}

int compare_word_frequency(const void *a, const void *b) {
    const WordFrequency *freq_a = (const WordFrequency *)a;
    const WordFrequency *freq_b = (const WordFrequency *)b;

    return freq_b->frequency - freq_a->frequency;
}

void print_word_frequencies(WordFrequency *word_frequencies, int num_words) {
    qsort(word_frequencies, num_words, sizeof(WordFrequency), compare_word_frequency);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char data[MAX_WORD_LENGTH * 1000];
    WordFrequency word_frequencies[MAX_WORDS];
    int num_words = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(file, data);

    fclose(file);

    tokenize(data, word_frequencies, MAX_WORDS);

    print_word_frequencies(word_frequencies, num_words);

    return 0;
}