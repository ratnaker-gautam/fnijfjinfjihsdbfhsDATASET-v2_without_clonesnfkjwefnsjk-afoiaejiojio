//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000000
#define MAX_NUM_CHARACTERS 1000000

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency *word_frequency;
    int num_words;
} WordFrequencyTable;

void InitializeWordFrequencyTable(WordFrequencyTable *table) {
    table->word_frequency = (WordFrequency*)malloc(sizeof(WordFrequency) * MAX_NUM_WORDS);
    table->num_words = 0;
}

void AddWord(WordFrequencyTable *table, char *word) {
    int i;
    for (i = 0; i < table->num_words; i++) {
        if (strcmp(table->word_frequency[i].word, word) == 0) {
            table->word_frequency[i].frequency++;
            return;
        }
    }
    if (table->num_words >= MAX_NUM_WORDS) {
        printf("Error: maximum number of words exceeded.\n");
        exit(1);
    }
    table->word_frequency[table->num_words].word = strdup(word);
    table->word_frequency[table->num_words].frequency = 1;
    table->num_words++;
}

void PrintWordFrequencyTable(WordFrequencyTable *table) {
    int i;
    for (i = 0; i < table->num_words; i++) {
        printf("%s: %d\n", table->word_frequency[i].word, table->word_frequency[i].frequency);
    }
}

void FreeWordFrequencyTable(WordFrequencyTable *table) {
    int i;
    for (i = 0; i < table->num_words; i++) {
        free(table->word_frequency[i].word);
    }
    free(table->word_frequency);
}

int main() {
    char input_buffer[MAX_WORD_LENGTH];
    char *word;
    WordFrequencyTable table;

    InitializeWordFrequencyTable(&table);

    while (fgets(input_buffer, MAX_WORD_LENGTH, stdin)!= NULL) {
        word = strtok(input_buffer, ",.!?;:\"'");
        while (word!= NULL) {
            AddWord(&table, word);
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    PrintWordFrequencyTable(&table);

    FreeWordFrequencyTable(&table);

    return 0;
}