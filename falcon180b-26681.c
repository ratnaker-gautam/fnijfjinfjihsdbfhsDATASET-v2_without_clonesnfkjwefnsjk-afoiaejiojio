//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_TABLE_SIZE 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_TABLE_SIZE];
    int num_records;
} Table;

void initializeTable(Table *table) {
    table->num_records = 0;
}

int hash(char *key) {
    int hash_value = 0;
    while (*key) {
        hash_value = (hash_value * 31) ^ tolower(*key++);
    }
    return hash_value % MAX_TABLE_SIZE;
}

int addRecord(Table *table, char *key, char *value) {
    int index = hash(key);
    for (int i = 0; i < table->num_records; i++) {
        if (strcmp(table->records[index].key, key) == 0) {
            strcpy(table->records[index].value, value);
            return 1;
        }
        index = (index + 1) % MAX_TABLE_SIZE;
    }
    strcpy(table->records[index].key, key);
    strcpy(table->records[index].value, value);
    table->num_records++;
    return 0;
}

int searchRecord(Table *table, char *key) {
    int index = hash(key);
    for (int i = 0; i < table->num_records; i++) {
        if (strcmp(table->records[index].key, key) == 0) {
            return i;
        }
        index = (index + 1) % MAX_TABLE_SIZE;
    }
    return -1;
}

void printTable(Table *table) {
    for (int i = 0; i < table->num_records; i++) {
        printf("Key: %s, Value: %s\n", table->records[i].key, table->records[i].value);
    }
}

int main() {
    Table table;
    initializeTable(&table);

    addRecord(&table, "John", "25");
    addRecord(&table, "Mary", "30");
    addRecord(&table, "Bob", "40");

    printTable(&table);

    int index = searchRecord(&table, "John");
    if (index!= -1) {
        printf("Found record at index %d\n", index);
    } else {
        printf("Record not found\n");
    }

    return 0;
}