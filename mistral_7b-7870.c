//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TABLE_SIZE (int)(101 * 0.75)

typedef struct hash_node {
    char key[32];
    int value;
    struct hash_node *next;
} hash_node;

hash_node *table[TABLE_SIZE];

void hash_init() {
    int i;
    for (i = 0; i < TABLE_SIZE; ++i) {
        table[i] = NULL;
    }
}

unsigned long hash_func(const char *key) {
    unsigned long hash = 5381;
    int c;

    while ((c = *key++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }

    return hash % TABLE_SIZE;
}

void hash_insert(const char *key, int value) {
    unsigned long index = hash_func(key);
    hash_node *new_node = malloc(sizeof(hash_node));

    strcpy(new_node->key, key);
    new_node->value = value;
    new_node->next = table[index];

    table[index] = new_node;
}

int hash_search(const char *key) {
    unsigned long index = hash_func(key);
    hash_node *current = table[index];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }

    return -1;
}

int main() {
    hash_init();

    hash_insert("apple", 1);
    hash_insert("banana", 2);
    hash_insert("cherry", 3);

    printf("Value for key 'apple': %d\n", hash_search("apple"));
    printf("Value for key 'banana': %d\n", hash_search("banana"));
    printf("Value for key 'cherry': %d\n", hash_search("cherry"));

    hash_insert("apple", 10);

    printf("Value for key 'apple': %d\n", hash_search("apple"));

    return 0;
}