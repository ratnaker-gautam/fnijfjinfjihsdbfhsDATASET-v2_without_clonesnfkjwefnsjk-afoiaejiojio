//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define HASH_TABLE_SIZE 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[HASH_TABLE_SIZE];
    int num_records;
} HashTable;

int hash(char* key) {
    int hash_value = 0;
    int i = 0;
    while (key[i]!= '\0') {
        hash_value += key[i];
        i++;
    }
    return hash_value % HASH_TABLE_SIZE;
}

void insert(HashTable* table, char* key, char* value) {
    int index = hash(key);
    Record* record = &table->records[index];
    if (record->key[0] == '\0') {
        strcpy(record->key, key);
        strcpy(record->value, value);
        table->num_records++;
    } else {
        printf("Key already exists.\n");
    }
}

void search(HashTable* table, char* key) {
    int index = hash(key);
    Record* record = &table->records[index];
    if (record->key[0]!= '\0' && strcmp(record->key, key) == 0) {
        printf("Value: %s\n", record->value);
    } else {
        printf("Key not found.\n");
    }
}

void delete(HashTable* table, char* key) {
    int index = hash(key);
    Record* record = &table->records[index];
    if (record->key[0]!= '\0' && strcmp(record->key, key) == 0) {
        record->key[0] = '\0';
        record->value[0] = '\0';
        table->num_records--;
    } else {
        printf("Key not found.\n");
    }
}

int main() {
    HashTable table;
    table.num_records = 0;

    insert(&table, "Name", "John");
    insert(&table, "Age", "30");
    insert(&table, "City", "New York");

    search(&table, "Name");
    search(&table, "Address");

    delete(&table, "Age");
    delete(&table, "Address");

    return 0;
}