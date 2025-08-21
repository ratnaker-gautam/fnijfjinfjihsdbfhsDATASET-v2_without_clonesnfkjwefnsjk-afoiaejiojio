//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_KEY_LENGTH 20
#define MAX_VALUE_LENGTH 50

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

int insert(Database *db, const char *key, const char *value) {
    if (db->size < MAX_RECORDS) {
        strncpy(db->records[db->size].key, key, MAX_KEY_LENGTH);
        strncpy(db->records[db->size].value, value, MAX_VALUE_LENGTH);
        db->size++;
        return 0; // Success
    }
    return -1; // Database full
}

int search(Database *db, const char *key, char *result) {
    for (int i = 0; i < db->size; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            strncpy(result, db->records[i].value, MAX_VALUE_LENGTH);
            return 0; // Found
        }
    }
    return -1; // Not found
}

void print_records(Database *db) {
    printf("Database Records:\n");
    for (int i = 0; i < db->size; i++) {
        printf("Key: %s, Value: %s\n", db->records[i].key, db->records[i].value);
    }
}

int main() {
    Database db;
    initialize(&db);

    // Insert some records
    insert(&db, "name", "Alice");
    insert(&db, "age", "30");
    insert(&db, "city", "Wonderland");
    
    // Print current records
    print_records(&db);

    // Search for a record
    char result[MAX_VALUE_LENGTH];
    if (search(&db, "age", result) == 0) {
        printf("Found: Age is %s\n", result);
    } else {
        printf("Key 'age' not found.\n");
    }

    // Attempt to search for a non-existent key
    if (search(&db, "occupation", result) == 0) {
        printf("Found: Occupation is %s\n", result);
    } else {
        printf("Key 'occupation' not found.\n");
    }

    // Add more records
    insert(&db, "occupation", "Adventurer");
    insert(&db, "hobby", "Chess");

    // Print updated records
    print_records(&db);

    // Search for another record
    if (search(&db, "hobby", result) == 0) {
        printf("Found: Hobby is %s\n", result);
    } else {
        printf("Key 'hobby' not found.\n");
    }

    return 0;
}