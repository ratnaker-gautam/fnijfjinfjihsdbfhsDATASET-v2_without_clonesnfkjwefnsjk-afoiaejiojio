//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 128

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int count;
} Database;

void initDatabase(Database *db) {
    db->count = 0;
}

int addEntry(Database *db, const char *key, const char *value) {
    if (db->count >= MAX_ENTRIES) {
        return -1; // Database full
    }
    strncpy(db->entries[db->count].key, key, MAX_KEY_LENGTH);
    strncpy(db->entries[db->count].value, value, MAX_VALUE_LENGTH);
    db->count++;
    return 0; // Success
}

int findEntry(Database *db, const char *key, char *value) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            strncpy(value, db->entries[i].value, MAX_VALUE_LENGTH);
            return 0; // Found
        }
    }
    return -1; // Not found
}

void printDatabase(Database *db) {
    printf("Database Entries:\n");
    for (int i = 0; i < db->count; i++) {
        printf("Key: %s, Value: %s\n", db->entries[i].key, db->entries[i].value);
    }
}

void sortDatabase(Database *db) {
    for (int i = 0; i < db->count - 1; i++) {
        for (int j = i + 1; j < db->count; j++) {
            if (strcmp(db->entries[i].key, db->entries[j].key) > 0) {
                Entry temp = db->entries[i];
                db->entries[i] = db->entries[j];
                db->entries[j] = temp; // Swap
            }
        }
    }
}

void deleteEntry(Database *db, const char *key) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            // Shift the entries to fill the gap
            for (int j = i; j < db->count - 1; j++) {
                db->entries[j] = db->entries[j + 1];
            }
            db->count--;
            return;
        }
    }
}

int main() {
    Database db;
    initDatabase(&db);
    
    addEntry(&db, "alpha", "1.0");
    addEntry(&db, "beta", "2.0");
    addEntry(&db, "gamma", "3.0");

    printf("Before Sorting:\n");
    printDatabase(&db);

    sortDatabase(&db);
    printf("\nAfter Sorting:\n");
    printDatabase(&db);

    char value[MAX_VALUE_LENGTH];
    if (findEntry(&db, "beta", value) == 0) {
        printf("\nFound entry for key 'beta': %s\n", value);
    } else {
        printf("\nEntry for key 'beta' not found.\n");
    }

    printf("\nDeleting entry for key 'alpha'.\n");
    deleteEntry(&db, "alpha");
    printDatabase(&db);

    printf("\nAdding more entries...\n");
    addEntry(&db, "delta", "4.0");
    addEntry(&db, "epsilon", "5.0");
    
    sortDatabase(&db);
    printf("\nFinal Database Entries:\n");
    printDatabase(&db);

    return 0;
}