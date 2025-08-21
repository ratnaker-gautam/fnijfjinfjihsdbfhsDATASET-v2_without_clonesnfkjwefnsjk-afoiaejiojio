//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LEN 50
#define HASH_SIZE 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordEntry;

typedef struct {
    WordEntry *entries;
    int size;
    int capacity;
} HashTable;

unsigned long hash(const char *str, int size) {
    unsigned long hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % size;
}

HashTable *newHashTable(int capacity) {
    HashTable *table = calloc(1, sizeof(HashTable));
    table->capacity = capacity;

    table->entries = calloc(capacity, sizeof(WordEntry));

    if (!table || !table->entries) {
        free(table);
        return NULL;
    }

    return table;
}

void freeHashTable(HashTable *table) {
    free(table->entries);
    free(table);
}

HashTable *insertWord(HashTable *table, const char *word) {
    int index = hash(word, table->capacity);

    if (table->entries[index].count > 0) {
        table->entries[index].count++;
    } else {
        strcpy(table->entries[index].word, word);
        table->entries[index].count = 1;
    }

    return table;
}

void printWordFrequencies(HashTable *table) {
    int i;

    for (i = 0; i < table->capacity; i++) {
        if (table->entries[i].count > 0) {
            printf("%s: %d\n", table->entries[i].word, table->entries[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    HashTable *table = NULL;
    int i;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    table = newHashTable(HASH_SIZE);

    if (!table) {
        perror("Error allocating memory");
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");

    if (!file) {
        perror("Error opening file");
        freeHashTable(table);
        return EXIT_FAILURE;
    }

    char buffer[MAX_WORD_LEN];
    bool inWord = false;

    while (fscanf(file, "%s%*c", buffer) != EOF) {
        for (i = 0; i < strlen(buffer); i++) {
            buffer[i] = tolower(buffer[i]);
        }

        table = insertWord(table, buffer);
    }

    fclose(file);

    printWordFrequencies(table);

    freeHashTable(table);

    return EXIT_SUCCESS;
}