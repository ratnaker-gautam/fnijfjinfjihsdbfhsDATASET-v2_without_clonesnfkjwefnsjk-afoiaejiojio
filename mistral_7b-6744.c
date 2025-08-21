//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 101

typedef struct HashNode {
    char *symbol;
    char earthSymbol;
    struct HashNode *next;
} HashNode;

HashNode *table[TABLE_SIZE];

void initHashTable() {
    int i;

    for (i = 0; i < TABLE_SIZE; i++)
        table[i] = NULL;
}

int hashFunction(char *symbol) {
    int hash = 0;
    int i;

    for (i = 0; symbol[i]; i++)
        hash = (hash * 31 + symbol[i]) & (TABLE_SIZE - 1);

    return hash;
}

void insertSymbol(char *symbol, char earthSymbol) {
    int hashIndex = hashFunction(symbol);
    HashNode *newNode = (HashNode *) malloc(sizeof(HashNode));
    newNode->symbol = strdup(symbol);
    newNode->earthSymbol = earthSymbol;
    newNode->next = table[hashIndex];
    table[hashIndex] = newNode;
}

char translateAlienSymbol(char *alienSymbol) {
    int hashIndex = hashFunction(alienSymbol);
    HashNode *node = table[hashIndex];

    while (node) {
        if (strcmp(node->symbol, alienSymbol) == 0)
            return node->earthSymbol;
        node = node->next;
    }

    fprintf(stderr, "Unknown Alien symbol: %s\n", alienSymbol);
    exit(EXIT_FAILURE);
}

int main() {
    char *aliens[] = {"Zork", "Xax", "Blargh", "Quux", "Graa", "Meep", "Bork"};
    char *earthSymbols[] = {"A", "B", "C", "D", "E", "F", "G"};
    int i;

    initHashTable();

    for (i = 0; i < 7; i++)
        insertSymbol(aliens[i], earthSymbols[i]);

    for (i = 0; i < 7; i++)
        printf("%c -> %c\n", aliens[i][0], translateAlienSymbol(aliens[i]));

    return 0;
}