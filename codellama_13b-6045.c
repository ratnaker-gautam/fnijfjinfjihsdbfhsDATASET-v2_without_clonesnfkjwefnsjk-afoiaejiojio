//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: detailed
/*
 *  Unique C Database Indexing System Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_KEY_SIZE 256
#define MAX_VALUE_SIZE 1024

// Structure to store a record
typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

// Structure to store a hash table
typedef struct {
    Record records[MAX_RECORDS];
    int num_records;
} HashTable;

// Hash function
unsigned int hash(const char *key) {
    unsigned int hash = 0;
    int c;
    while ((c = *key++)) {
        hash = hash * 33 + c;
    }
    return hash;
}

// Insert a record into the hash table
void insert(HashTable *table, const char *key, const char *value) {
    unsigned int index = hash(key) % MAX_RECORDS;
    if (table->records[index].key[0] == '\0') {
        strcpy(table->records[index].key, key);
        strcpy(table->records[index].value, value);
        table->num_records++;
    }
}

// Search for a record in the hash table
int search(HashTable *table, const char *key) {
    unsigned int index = hash(key) % MAX_RECORDS;
    if (strcmp(table->records[index].key, key) == 0) {
        return index;
    }
    return -1;
}

// Delete a record from the hash table
void delete(HashTable *table, const char *key) {
    unsigned int index = hash(key) % MAX_RECORDS;
    if (strcmp(table->records[index].key, key) == 0) {
        table->records[index].key[0] = '\0';
        table->records[index].value[0] = '\0';
        table->num_records--;
    }
}

int main() {
    HashTable table;
    table.num_records = 0;

    // Insert some records
    insert(&table, "John", "Doe");
    insert(&table, "Jane", "Doe");
    insert(&table, "John", "Smith");

    // Search for a record
    int index = search(&table, "John");
    if (index >= 0) {
        printf("Found record: %s\n", table.records[index].value);
    } else {
        printf("Record not found\n");
    }

    // Delete a record
    delete(&table, "John");
    printf("Number of records: %d\n", table.num_records);

    return 0;
}