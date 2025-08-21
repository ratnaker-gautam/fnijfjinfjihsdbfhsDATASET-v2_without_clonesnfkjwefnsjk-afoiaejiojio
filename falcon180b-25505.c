//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *key;
    int value;
} Pair;

Pair *createPair(char *key, int value) {
    Pair *pair = (Pair *)malloc(sizeof(Pair));
    pair->key = strdup(key);
    pair->value = value;
    return pair;
}

void destroyPair(Pair *pair) {
    free(pair->key);
    free(pair);
}

void insert(Pair **table, char *key, int value) {
    int hash = hashFunction(key);
    Pair *pair = createPair(key, value);

    if (table[hash] == NULL) {
        table[hash] = pair;
    } else {
        while (table[hash]!= NULL) {
            if (strcmp(table[hash]->key, key) == 0) {
                table[hash]->value = value;
                return;
            }
            hash = (hash + 1) % MAX_SIZE;
        }
        table[hash] = pair;
    }
}

int search(Pair **table, char *key) {
    int hash = hashFunction(key);

    while (table[hash]!= NULL) {
        if (strcmp(table[hash]->key, key) == 0) {
            return table[hash]->value;
        }
        hash = (hash + 1) % MAX_SIZE;
    }
    return -1;
}

int hashFunction(char *key) {
    int hash = 0;
    int i = 0;

    while (key[i]!= '\0') {
        hash += key[i];
        i++;
    }

    return hash % MAX_SIZE;
}

int main() {
    Pair *table[MAX_SIZE];
    memset(table, 0, sizeof(table));

    insert(table, "apple", 1);
    insert(table, "banana", 2);
    insert(table, "orange", 3);

    int value = search(table, "banana");
    printf("Value of banana: %d\n", value);

    destroyPair(table[hashFunction("banana")]);
    value = search(table, "banana");
    printf("Value of banana after deletion: %d\n", value);

    return 0;
}