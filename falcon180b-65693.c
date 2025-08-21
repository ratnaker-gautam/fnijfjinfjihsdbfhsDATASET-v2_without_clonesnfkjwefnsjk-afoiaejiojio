//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency word_frequencies[MAX_WORDS];
    int num_words;
} WordFrequencyTable;

int compare_word_frequency(const void *a, const void *b) {
    const WordFrequency *word_frequency_a = (const WordFrequency *)a;
    const WordFrequency *word_frequency_b = (const WordFrequency *)b;
    return strcmp(word_frequency_a->word, word_frequency_b->word);
}

void add_word(WordFrequencyTable *table, const char *word) {
    int i;
    for (i = 0; i < table->num_words; i++) {
        if (strcmp(table->word_frequencies[i].word, word) == 0) {
            table->word_frequencies[i].frequency++;
            return;
        }
    }
    if (table->num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(table->word_frequencies[table->num_words].word, word);
    table->word_frequencies[table->num_words].frequency = 1;
    table->num_words++;
    qsort(table->word_frequencies, table->num_words, sizeof(WordFrequency), compare_word_frequency);
}

void print_word_frequencies(WordFrequencyTable *table) {
    int i;
    for (i = 0; i < table->num_words; i++) {
        printf("%s: %d\n", table->word_frequencies[i].word, table->word_frequencies[i].frequency);
    }
}

int main() {
    WordFrequencyTable table;
    table.num_words = 0;
    while (fgets(table.word_frequencies[table.num_words].word, MAX_WORD_LENGTH, stdin)!= NULL) {
        table.word_frequencies[table.num_words].frequency = 1;
        table.num_words++;
        if (table.num_words >= MAX_WORDS) {
            printf("Error: Maximum number of words reached.\n");
            exit(1);
        }
    }
    qsort(table.word_frequencies, table.num_words, sizeof(WordFrequency), compare_word_frequency);
    print_word_frequencies(&table);
    return 0;
}