//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define TABLE_SIZE 10000

typedef struct Word {
    char *word;
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int hashFunction(char *str) {
    int hash = 5381;
    for (int i = 0; str[i]; i++) {
        hash = ((hash << 5) + hash) + str[i];
    }
    return hash % TABLE_SIZE;
}

void addWord(Word **table, char *word) {
    int index = hashFunction(word);
    if (!table[index]) {
        table[index] = malloc(sizeof(Word));
        table[index]->word = strdup(word);
        table[index]->count = 1;
    } else {
        table[index]->count++;
    }
}

void printTable(Word **table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i]) {
            printf("%s: %d\n", table[i]->word, table[i]->count);
            free(table[i]->word);
            free(table[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Word *table[TABLE_SIZE] = {0};

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), file)) {
        toLowerCase(line);
        token = strtok(line, " ");
        while (token) {
            addWord(table, token);
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printTable(table);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i]) {
            free(table[i]->word);
            free(table[i]);
        }
    }

    return 0;
}