//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define HASH_TABLE_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
    Record records[HASH_TABLE_SIZE];
    int numRecords;
} HashTable;

int hash(char* key) {
    int sum = 0;
    while (*key) {
        sum += *key;
        key++;
    }
    return sum % HASH_TABLE_SIZE;
}

void insert(HashTable* table, char* key, char* value) {
    int index = hash(key);
    Record* record = &table->records[index];
    if (record->key[0] == '\0') {
        strcpy(record->key, key);
        strcpy(record->value, value);
        table->numRecords++;
    } else {
        printf("Key already exists.\n");
    }
}

void search(HashTable* table, char* key) {
    int index = hash(key);
    Record* record = &table->records[index];
    if (record->key[0]!= '\0') {
        if (strcmp(record->key, key) == 0) {
            printf("Value: %s\n", record->value);
        } else {
            printf("Key not found.\n");
        }
    } else {
        printf("Key not found.\n");
    }
}

void delete(HashTable* table, char* key) {
    int index = hash(key);
    Record* record = &table->records[index];
    if (record->key[0]!= '\0') {
        if (strcmp(record->key, key) == 0) {
            record->key[0] = '\0';
            table->numRecords--;
        } else {
            printf("Key not found.\n");
        }
    } else {
        printf("Key not found.\n");
    }
}

int main() {
    HashTable table;
    table.numRecords = 0;
    insert(&table, "apple", "red");
    insert(&table, "banana", "yellow");
    insert(&table, "cherry", "red");
    search(&table, "apple");
    search(&table, "orange");
    delete(&table, "banana");
    search(&table, "banana");
    return 0;
}