//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    int size;
    WordFrequency words[MAX_WORDS];
} WordFrequencyTable;

void initializeTable(WordFrequencyTable *table) {
    table->size = 0;
}

int compareWords(const void *a, const void *b) {
    WordFrequency wordA = *(WordFrequency *)a;
    WordFrequency wordB = *(WordFrequency *)b;

    return strcmp(wordA.word, wordB.word);
}

void addWord(WordFrequencyTable *table, char *word) {
    int i;
    for (i = 0; i < table->size; i++) {
        if (strcmp(table->words[i].word, word) == 0) {
            table->words[i].frequency++;
            return;
        }
    }

    if (table->size >= MAX_WORDS) {
        printf("Error: Table is full.\n");
        return;
    }

    strcpy(table->words[table->size].word, word);
    table->words[table->size].frequency = 1;
    table->size++;

    qsort(table->words, table->size, sizeof(WordFrequency), compareWords);
}

void printTable(WordFrequencyTable *table) {
    int i;
    for (i = 0; i < table->size; i++) {
        printf("%s: %d\n", table->words[i].word, table->words[i].frequency);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequencyTable table;

    initializeTable(&table);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i, j;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i + j]) && j < MAX_WORD_LENGTH - 1) {
                    word[j] = tolower(line[i + j]);
                    j++;
                }
                word[j] = '\0';
                addWord(&table, word);
            }
        }
    }

    fclose(file);

    printTable(&table);

    return 0;
}