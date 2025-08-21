//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_SIZE 1000000
#define MAX_VALUE 1000

typedef struct {
    int key;
    int value;
} KeyValue;

typedef struct {
    KeyValue data[MAX_SIZE];
    int size;
} HashTable;

void init(HashTable* table) {
    memset(table, 0, sizeof(HashTable));
}

int hash(int key) {
    return key % MAX_SIZE;
}

void insert(HashTable* table, int key, int value) {
    int index = hash(key);
    KeyValue* kv = &table->data[index];
    while (kv->key!= -1 && kv->key!= key) {
        kv++;
    }
    if (kv->key == -1) {
        table->size++;
    }
    kv->key = key;
    kv->value = value;
}

int search(HashTable* table, int key) {
    int index = hash(key);
    KeyValue* kv = &table->data[index];
    while (kv->key!= -1 && kv->key!= key) {
        kv++;
    }
    if (kv->key == -1) {
        return -1;
    }
    return kv->value;
}

int main() {
    HashTable table;
    init(&table);

    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        insert(&table, i, i * MAX_VALUE);
    }

    int j;
    for (j = 0; j < MAX_SIZE; j++) {
        int value = search(&table, j);
        printf("%d -> %d\n", j, value);
    }

    return 0;
}