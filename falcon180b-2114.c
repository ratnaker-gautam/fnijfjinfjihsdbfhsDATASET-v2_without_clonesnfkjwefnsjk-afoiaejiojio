//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initialize_word_frequency_table(WordFrequency *table) {
    for (int i = 0; i < MAX_WORDS; i++) {
        table[i].word[0] = '\0';
        table[i].count = 0;
    }
}

int compare_word_frequency(const void *a, const void *b) {
    WordFrequency *freq_a = (WordFrequency *)a;
    WordFrequency *freq_b = (WordFrequency *)b;

    if (freq_a->count > freq_b->count) {
        return -1;
    } else if (freq_a->count < freq_b->count) {
        return 1;
    } else {
        return 0;
    }
}

void print_word_frequency_table(WordFrequency *table, int num_words) {
    qsort(table, num_words, sizeof(WordFrequency), compare_word_frequency);

    for (int i = 0; i < num_words; i++) {
        if (table[i].word[0]!= '\0') {
            printf("%s: %d\n", table[i].word, table[i].count);
        }
    }
}

int main() {
    FILE *input_file;
    char input_buffer[MAX_WORD_LENGTH];
    WordFrequency word_frequency_table[MAX_WORDS];

    initialize_word_frequency_table(word_frequency_table);

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(input_buffer, MAX_WORD_LENGTH, input_file)!= NULL) {
        char *token = strtok(input_buffer, ",.?!;:");

        while (token!= NULL) {
            token = strtok(NULL, ",.?!;:");

            if (token!= NULL) {
                strcpy(word_frequency_table[0].word, token);
                word_frequency_table[0].count++;
            }
        }
    }

    fclose(input_file);

    int num_words = 0;

    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_frequency_table[i].word[0]!= '\0') {
            num_words++;
        }
    }

    print_word_frequency_table(word_frequency_table, num_words);

    return 0;
}