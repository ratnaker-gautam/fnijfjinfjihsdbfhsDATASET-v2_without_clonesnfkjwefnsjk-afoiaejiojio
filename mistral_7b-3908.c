//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define TABLE_SIZE 100003

typedef struct Node {
    uint32_t key;
    void *data;
    struct Node *next;
} Node;

Node *table[TABLE_SIZE];

void hash_function(const uint8_t *str, uint32_t *hash) {
    for (int i = 0; i < strlen((const char *)str); i++) {
        *hash ^= str[i];
        *hash = (*hash << 1) | (*hash >> 31);
    }
    *hash %= TABLE_SIZE;
}

void put(uint32_t key, void *data) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->key = key;
    new_node->data = data;
    new_node->next = table[key];
    table[key] = new_node;
}

void *get(uint32_t key) {
    Node *node = table[key];
    if (!node) return NULL;
    while (node->next) node = node->next;
    return node->data;
}

int main() {
    const char *str = "Lorem ipsum dolor sit amet, consectetur adipiscing elit.";
    void *data;
    uint32_t hash;

    hash_function((const uint8_t *)str, &hash);

    data = malloc(strlen((const char *)"Example data") + 1);
    strcpy((char *)data, "Example data");

    put(hash, data);

    data = get(hash);
    printf("Retrieved data: %s\n", (const char *)data);

    free(data);

    return 0;
}