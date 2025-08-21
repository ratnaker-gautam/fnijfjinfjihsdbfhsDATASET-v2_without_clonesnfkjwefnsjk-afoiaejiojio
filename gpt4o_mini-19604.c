//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define KEY_LENGTH 50
#define VALUE_LENGTH 200

typedef struct {
    char key[KEY_LENGTH];
    char value[VALUE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

void initializeDatabase(Database *db) {
    db->count = 0;
}

int addRecord(Database *db, const char *key, const char *value) {
    if (db->count >= MAX_RECORDS) {
        return -1; // Database full
    }
    
    strcpy(db->records[db->count].key, key);
    strcpy(db->records[db->count].value, value);
    db->count++;
    return 0; // Success
}

int findRecord(Database *db, const char *key, char *value) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            strcpy(value, db->records[i].value);
            return 1; // Found
        }
    }
    return 0; // Not found
}

void displayDatabase(Database *db) {
    for (int i = 0; i < db->count; i++) {
        printf("Key: %s, Value: %s\n", db->records[i].key, db->records[i].value);
    }
}

int deleteRecord(Database *db, const char *key) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            for (int j = i; j < db->count - 1; j++) {
                db->records[j] = db->records[j + 1];
            }
            db->count--;
            return 1; // Deleted
        }
    }
    return 0; // Not found
}

void sortDatabase(Database *db) {
    for (int i = 0; i < db->count - 1; i++) {
        for (int j = i + 1; j < db->count; j++) {
            if (strcmp(db->records[i].key, db->records[j].key) > 0) {
                Record temp = db->records[i];
                db->records[i] = db->records[j];
                db->records[j] = temp;
            }
        }
    }
}

void runDatabase() {
    Database db;
    initializeDatabase(&db);
    
    addRecord(&db, "apples", "10");
    addRecord(&db, "oranges", "20");
    addRecord(&db, "bananas", "15");
    addRecord(&db, "grapes", "5");
    
    printf("Initial Database:\n");
    displayDatabase(&db);
    
    printf("\nSearching for 'oranges':\n");
    char value[VALUE_LENGTH];
    if (findRecord(&db, "oranges", value)) {
        printf("Found: %s\n", value);
    } else {
        printf("Not found.\n");
    }

    printf("\nDeleting 'bananas'.\n");
    if (deleteRecord(&db, "bananas")) {
        printf("Record deleted successfully.\n");
    } else {
        printf("Record not found.\n");
    }

    printf("\nDatabase after deletion:\n");
    displayDatabase(&db);

    printf("\nSorting database...\n");
    sortDatabase(&db);

    printf("\nSorted Database:\n");
    displayDatabase(&db);
}

int main() {
    runDatabase();
    return 0;
}