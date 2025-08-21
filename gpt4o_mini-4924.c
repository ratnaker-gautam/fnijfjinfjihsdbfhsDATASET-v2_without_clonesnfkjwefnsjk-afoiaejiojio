//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int count;
} Database;

void initializeDatabase(Database *db) {
    db->count = 0;
}

int addEntry(Database *db, const char *key, const char *value) {
    if (db->count >= MAX_ENTRIES) {
        printf("Database is full, cannot add more entries.\n");
        return -1;
    }
    strncpy(db->entries[db->count].key, key, MAX_KEY_LENGTH);
    strncpy(db->entries[db->count].value, value, MAX_VALUE_LENGTH);
    db->count++;
    return 0;
}

const char *getValue(Database *db, const char *key) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            return db->entries[i].value;
        }
    }
    return NULL;
}

void printDatabase(Database *db) {
    printf("\nDatabase Contents:\n");
    for (int i = 0; i < db->count; i++) {
        printf("Key: %s, Value: %s\n", db->entries[i].key, db->entries[i].value);
    }
}

void freeDatabase(Database *db) {
    // In the current implementation, no dynamic memory allocation is done,
    // but this function is here in case of future expansions.
}

int main() {
    Database db;
    initializeDatabase(&db);

    addEntry(&db, "name", "Alice");
    addEntry(&db, "age", "30");
    addEntry(&db, "city", "Wonderland");
    addEntry(&db, "profession", "Adventurer");

    printDatabase(&db);

    const char *value = getValue(&db, "age");
    if (value) {
        printf("\nRetrieved Value for 'age': %s\n", value);
    } else {
        printf("\nNo entry found for 'age'.\n");
    }

    value = getValue(&db, "country");
    if (value) {
        printf("\nRetrieved Value for 'country': %s\n", value);
    } else {
        printf("\nNo entry found for 'country'.\n");
    }

    freeDatabase(&db);
    
    return 0;
}