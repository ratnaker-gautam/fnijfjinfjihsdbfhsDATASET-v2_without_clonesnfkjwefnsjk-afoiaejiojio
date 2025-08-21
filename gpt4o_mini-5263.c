//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int size;
} Database;

void initialize(Database *db) {
    db->size = 0;
}

void insert(Database *db, const char *key, const char *value) {
    if (db->size >= MAX_RECORDS) {
        printf("Database is full, cannot insert more records.\n");
        return;
    }

    strncpy(db->records[db->size].key, key, MAX_KEY_LENGTH);
    strncpy(db->records[db->size].value, value, MAX_VALUE_LENGTH);
    db->size++;
}

int find(Database *db, const char *key, char *output) {
    for (int i = 0; i < db->size; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            strncpy(output, db->records[i].value, MAX_VALUE_LENGTH);
            return 1; // Found
        }
    }
    return 0; // Not found
}

void display(Database *db) {
    printf("\nDatabase Records:\n");
    for (int i = 0; i < db->size; i++) {
        printf("Key: %s, Value: %s\n", db->records[i].key, db->records[i].value);
    }
}

int main() {
    Database db;
    initialize(&db);

    insert(&db, "name", "Alice");
    insert(&db, "occupation", "Engineer");
    insert(&db, "country", "Wonderland");
    insert(&db, "hobby", "Painting");

    display(&db);

    char output[MAX_VALUE_LENGTH];
    const char *searchKey = "occupation";

    if (find(&db, searchKey, output)) {
        printf("Found value for '%s': %s\n", searchKey, output);
    } else {
        printf("Key '%s' not found in database.\n", searchKey);
    }

    searchKey = "age";

    if (find(&db, searchKey, output)) {
        printf("Found value for '%s': %s\n", searchKey, output);
    } else {
        printf("Key '%s' not found in database.\n", searchKey);
    }

    return 0;
}