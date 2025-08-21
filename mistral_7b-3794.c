//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 101

typedef struct {
    char key[32];
    int value;
    int hash;
} Entry;

Entry *table;

unsigned int hash_func(const char *str) {
    unsigned int hash = 5381;
    int c;

    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }

    return hash % TABLE_SIZE;
}

void init_table() {
    int i;

    table = calloc(TABLE_SIZE, sizeof(Entry));
    if (!table) {
        fprintf(stderr, "Error: Failed to allocate memory for hash table\n");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < TABLE_SIZE; i++) {
        table[i].hash = i;
    }
}

int search(const char *key, int value) {
    unsigned int hash;
    int i;

    hash = hash_func(key);

    for (i = hash; ; i = (i + 1) % TABLE_SIZE) {
        if (!strcmp(table[i].key, key)) {
            if (table[i].value == value) {
                return i;
            }
            continue;
        }

        if (table[i].hash == -1) {
            break;
        }
    }

    return -1;
}

void insert(const char *key, int value) {
    unsigned int hash;
    int i;

    hash = hash_func(key);

    for (i = hash; ; i = (i + 1) % TABLE_SIZE) {
        if (table[i].hash == -1) {
            strcpy(table[i].key, key);
            table[i].value = value;
            table[i].hash = hash;
            break;
        }
    }
}

int main() {
    init_table();

    insert("apple", 1);
    insert("banana", 2);
    insert("orange", 3);
    insert("grape", 4);

    printf("Searching for 'apple' with value 1: %d\n", search("apple", 1));
    printf("Searching for 'banana' with value 1: %d\n", search("banana", 1));

    insert("apple", 5);

    printf("Searching for 'apple' with value 1: %d\n", search("apple", 1));
    printf("Searching for 'apple' with value 5: %d\n", search("apple", 5));

    return 0;
}