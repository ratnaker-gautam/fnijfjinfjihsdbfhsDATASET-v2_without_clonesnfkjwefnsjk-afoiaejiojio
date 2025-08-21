//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordFrequency;

void initialize_frequency_table(WordFrequency *table, int size) {
    for (int i = 0; i < size; i++) {
        table[i].count = 0;
        strcpy(table[i].word, "");
    }
}

void add_word(WordFrequency *table, char *word) {
    int i;
    for (i = 0; i < MAX_WORD_SIZE; i++) {
        if (table[i].count == 0 || strcmp(table[i].word, word) > 0) {
            strcpy(table[i].word, word);
            table[i].count = 1;
            return;
        }
    }
}

void print_frequency_table(WordFrequency *table, int size) {
    for (int i = 0; i < size; i++) {
        if (table[i].count > 0) {
            printf("%s: %d\n", table[i].word, table[i].count);
        }
    }
}

int main() {
    FILE *input_file;
    char input_buffer[MAX_WORD_SIZE];
    char *word;
    WordFrequency frequency_table[MAX_WORD_SIZE];

    initialize_frequency_table(frequency_table, MAX_WORD_SIZE);

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(input_buffer, MAX_WORD_SIZE, input_file)!= NULL) {
        word = strtok(input_buffer, ",.?!;:");
        while (word!= NULL) {
            add_word(frequency_table, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    print_frequency_table(frequency_table, MAX_WORD_SIZE);

    return 0;
}