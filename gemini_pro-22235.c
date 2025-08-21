//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define NUM_BUCKETS 10

typedef struct node {
    int value;
    struct node *next;
} node_t;

typedef struct bucket {
    node_t *head;
    node_t *tail;
} bucket_t;

typedef struct hash_table {
    bucket_t buckets[NUM_BUCKETS];
} hash_table_t;

void init_hash_table(hash_table_t *hash_table) {
    for (int i = 0; i < NUM_BUCKETS; i++) {
        hash_table->buckets[i].head = NULL;
        hash_table->buckets[i].tail = NULL;
    }
}

void insert_into_hash_table(hash_table_t *hash_table, int value) {
    int bucket_index = value % NUM_BUCKETS;
    bucket_t *bucket = &hash_table->buckets[bucket_index];

    node_t *new_node = malloc(sizeof(node_t));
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

void print_hash_table(hash_table_t *hash_table) {
    for (int i = 0; i < NUM_BUCKETS; i++) {
        bucket_t *bucket = &hash_table->buckets[i];

        printf("Bucket %d: ", i);

        node_t *current_node = bucket->head;
        while (current_node != NULL) {
            printf("%d -> ", current_node->value);
            current_node = current_node->next;
        }

        printf("NULL\n");
    }
}

int main() {
    hash_table_t hash_table;
    init_hash_table(&hash_table);

    insert_into_hash_table(&hash_table, 1);
    insert_into_hash_table(&hash_table, 2);
    insert_into_hash_table(&hash_table, 3);
    insert_into_hash_table(&hash_table, 4);
    insert_into_hash_table(&hash_table, 5);
    insert_into_hash_table(&hash_table, 6);
    insert_into_hash_table(&hash_table, 7);
    insert_into_hash_table(&hash_table, 8);
    insert_into_hash_table(&hash_table, 9);
    insert_into_hash_table(&hash_table, 10);

    print_hash_table(&hash_table);

    return 0;
}