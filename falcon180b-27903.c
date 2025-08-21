//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INDEXES 10
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Index;

typedef struct {
    Index indexes[MAX_INDEXES];
    int numIndexes;
} Database;

void createIndex(Database* db, char* key, char* value) {
    Index index;
    strcpy(index.key, key);
    strcpy(index.value, value);
    if (db->numIndexes >= MAX_INDEXES) {
        printf("Error: maximum number of indexes reached.\n");
        return;
    }
    db->indexes[db->numIndexes++] = index;
}

void searchIndex(Database* db, char* key) {
    for (int i = 0; i < db->numIndexes; i++) {
        if (strcmp(db->indexes[i].key, key) == 0) {
            printf("Value: %s\n", db->indexes[i].value);
            return;
        }
    }
    printf("Value not found.\n");
}

int main() {
    Database db;
    db.numIndexes = 0;

    createIndex(&db, "name", "John");
    createIndex(&db, "age", "30");
    createIndex(&db, "city", "New York");

    searchIndex(&db, "name");
    searchIndex(&db, "age");
    searchIndex(&db, "city");

    return 0;
}