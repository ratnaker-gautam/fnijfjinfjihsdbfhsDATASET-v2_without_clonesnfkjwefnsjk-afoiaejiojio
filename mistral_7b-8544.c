//MISTRAL-7B DATASET v1.0 Category: Database Indexing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 101
#define KEY_MAX_LENGTH 10
#define VALUE_MAX_LENGTH 20

typedef struct {
    int key;
    char value[VALUE_MAX_LENGTH];
} Record;

typedef struct HashNode {
    Record data;
    struct HashNode *next;
} HashNode;

unsigned int hash(int key) {
    return key % TABLE_SIZE;
}

void init_hash_table(HashNode **table) {
    int i;
    *table = calloc(TABLE_SIZE, sizeof(HashNode));
    if (*table == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    for (i = 0; i < TABLE_SIZE; i++) {
        (*table)[i].next = NULL;
    }
}

void insert_record(HashNode **table, int key, char *value) {
    int index = hash(key);
    HashNode *new_node = calloc(1, sizeof(HashNode));
    if (new_node == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    strcpy(new_node->data.value, value);
    new_node->data.key = key;
    HashNode *current = (*table)[index].next;
    (*table)[index].next = new_node;
}

Record *search_record(HashNode **table, int key) {
    int index = hash(key);
    HashNode *current = (*table)[index].next;
    while (current != NULL && current->data.key != key) {
        current = current->next;
    }
    if (current == NULL) {
        return NULL;
    }
    return &current->data;
}

int main() {
    HashNode *table;
    init_hash_table(&table);

    insert_record(&table, 1, "Apple");
    insert_record(&table, 2, "Banana");
    insert_record(&table, 1, "Orange"); // Overwriting the previous record with key 1

    Record *record;
    record = search_record(&table, 1);
    if (record != NULL) {
        printf("Key: %d, Value: %s\n", record->key, record->value);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}