//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_INDEXES 10

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record record;
    int index;
} Index;

Index database[MAX_NUM_INDEXES];
int num_indexes = 0;

void add_record(char* key, char* value) {
    if (num_indexes >= MAX_NUM_INDEXES) {
        printf("Error: database is full.\n");
        return;
    }
    strcpy(database[num_indexes].record.key, key);
    strcpy(database[num_indexes].record.value, value);
    num_indexes++;
}

void search_database(char* key) {
    for (int i = 0; i < num_indexes; i++) {
        if (strcmp(database[i].record.key, key) == 0) {
            printf("Record found:\nKey: %s\nValue: %s\n", database[i].record.key, database[i].record.value);
            return;
        }
    }
    printf("Record not found.\n");
}

int main() {
    add_record("John", "25");
    add_record("Jane", "30");
    add_record("Bob", "50");

    search_database("John");
    search_database("Jane");
    search_database("Bob");
    search_database("Alice");

    return 0;
}