//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 100
#define MAX_SIZE 1000

typedef struct node {
    int value;
    struct node *next;
} node_t;

typedef struct bucket {
    node_t *head;
    node_t *tail;
} bucket_t;

typedef struct hash_table {
    bucket_t *buckets;
    int size;
} hash_table_t;

hash_table_t *create_hash_table(int size) {
    hash_table_t *hash_table = (hash_table_t *)malloc(sizeof(hash_table_t));
    if (hash_table == NULL) {
        return NULL;
    }

    hash_table->buckets = (bucket_t *)malloc(sizeof(bucket_t) * size);
    if (hash_table->buckets == NULL) {
        free(hash_table);
        return NULL;
    }

    for (int i = 0; i < size; i++) {
        hash_table->buckets[i].head = NULL;
        hash_table->buckets[i].tail = NULL;
    }

    hash_table->size = size;

    return hash_table;
}

void destroy_hash_table(hash_table_t *hash_table) {
    for (int i = 0; i < hash_table->size; i++) {
        node_t *current = hash_table->buckets[i].head;
        while (current != NULL) {
            node_t *next = current->next;
            free(current);
            current = next;
        }
    }

    free(hash_table->buckets);
    free(hash_table);
}

int hash_function(int value, int size) {
    return value % size;
}

void insert_into_hash_table(hash_table_t *hash_table, int value) {
    int bucket_index = hash_function(value, hash_table->size);
    bucket_t *bucket = &hash_table->buckets[bucket_index];

    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    if (new_node == NULL) {
        return;
    }

    new_node->value = value;
    new_node->next = NULL;

    if (bucket->head == NULL) {
        bucket->head = new_node;
        bucket->tail = new_node;
    } else {
        bucket->tail->next = new_node;
        bucket->tail = new_node;
    }
}

int search_in_hash_table(hash_table_t *hash_table, int value) {
    int bucket_index = hash_function(value, hash_table->size);
    bucket_t *bucket = &hash_table->buckets[bucket_index];

    node_t *current = bucket->head;
    while (current != NULL) {
        if (current->value == value) {
            return 1;
        }

        current = current->next;
    }

    return 0;
}

int main() {
    hash_table_t *hash_table = create_hash_table(MAX_SIZE);
    if (hash_table == NULL) {
        return 1;
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        insert_into_hash_table(hash_table, i);
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        if (search_in_hash_table(hash_table, i)) {
            printf("Found the value %d in the hash table!\n", i);
        }
    }

    destroy_hash_table(hash_table);

    return 0;
}