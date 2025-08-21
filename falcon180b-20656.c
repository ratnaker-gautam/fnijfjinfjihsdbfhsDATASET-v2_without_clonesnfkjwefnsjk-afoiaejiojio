//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELDS 100
#define MAX_FIELD_LEN 100
#define MAX_RECORDS 1000
#define HASH_SIZE 100000

typedef struct {
    char *field[MAX_FIELDS];
    int field_len[MAX_FIELDS];
    int num_fields;
} Record;

typedef struct {
    Record record;
    int next;
} HashNode;

HashNode *hash_table[HASH_SIZE];

int hash_func(char *key) {
    int sum = 0;
    while (*key) {
        sum += *key;
        key++;
    }
    return sum % HASH_SIZE;
}

void init_hash_table() {
    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        hash_table[i] = NULL;
    }
}

void insert_record(char *key, Record record) {
    int index = hash_func(key);
    HashNode *node = hash_table[index];
    while (node!= NULL) {
        if (strcmp(node->record.field[0], key) == 0) {
            node->record = record;
            return;
        }
        node = node->next;
    }
    node = malloc(sizeof(HashNode));
    node->record = record;
    node->next = hash_table[index];
    hash_table[index] = node;
}

void search_record(char *key, Record *record) {
    int index = hash_func(key);
    HashNode *node = hash_table[index];
    while (node!= NULL) {
        if (strcmp(node->record.field[0], key) == 0) {
            *record = node->record;
            return;
        }
        node = node->next;
    }
}

int main() {
    init_hash_table();
    Record record;
    char *key = "John Doe";
    int i;
    for (i = 0; i < MAX_FIELDS; i++) {
        record.field[i] = malloc(MAX_FIELD_LEN);
        sprintf(record.field[i], "Field %d", i);
        record.field_len[i] = strlen(record.field[i]);
        record.num_fields++;
    }
    insert_record(key, record);
    Record retrieved_record;
    search_record(key, &retrieved_record);
    printf("Retrieved record for %s:\n", key);
    for (i = 0; i < retrieved_record.num_fields; i++) {
        printf("Field %d: %s\n", i, retrieved_record.field[i]);
    }
    return 0;
}