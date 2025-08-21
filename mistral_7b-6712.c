//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct HashNode {
    int key;
    int value;
    struct HashNode *next;
} HashNode;

typedef struct HashTable {
    int size;
    HashNode **data;
} HashTable;

unsigned long hash(int key) {
    unsigned long hash = 5381;
    int c;

    while (key) {
        c = (key & 0xff);
        key >>= 8;

        hash += c * 5381;
        /* hash * 33 + c */
    }

    return hash % 101;
}

HashNode* create_node(int key, int value) {
    HashNode *new_node = (HashNode*) malloc(sizeof(HashNode));

    if (!new_node) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    new_node->key = key;
    new_node->value = value;
    new_node->next = NULL;

    return new_node;
}

HashTable* create_hash_table(int size) {
    HashTable *table = (HashTable*) malloc(sizeof(HashTable));

    if (!table) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    table->size = size;
    table->data = (HashNode**) calloc(size, sizeof(HashNode*));

    if (!table->data) {
        printf("Memory allocation failed!\n");
        free(table);
        exit(EXIT_FAILURE);
    }

    return table;
}

void put(HashTable *table, int key, int value) {
    unsigned long index = hash(key) % table->size;
    HashNode *current, *new_node;

    current = table->data[index];

    while (current) {
        if (current->key == key) {
            current->value = value;
            return;
        }

        current = current->next;
    }

    new_node = create_node(key, value);
    table->data[index] = new_node;
}

int fibonacci(HashTable *table, int n) {
    if (n <= 1)
        return n;

    if (table->data[n])
        return table->data[n]->value;

    int result = fibonacci(table, n - 1) + fibonacci(table, n - 2);
    put(table, n, result);

    return result;
}

int main() {
    HashTable *table = create_hash_table(101);

    int n = 10;
    printf("Fibonacci number %d: %d\n", n, fibonacci(table, n));

    free(table->data);
    free(table);

    return 0;
}