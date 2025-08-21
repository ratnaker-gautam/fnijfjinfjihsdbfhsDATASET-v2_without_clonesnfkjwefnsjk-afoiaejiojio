//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_RECORDS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    int numRecords;
    Record records[MAX_NUM_RECORDS];
} Database;

void initializeDatabase(Database *db) {
    db->numRecords = 0;
}

void addRecord(Database *db, char *key, char *value) {
    if (db->numRecords >= MAX_NUM_RECORDS) {
        printf("Error: database is full\n");
        return;
    }

    strcpy(db->records[db->numRecords].key, key);
    strcpy(db->records[db->numRecords].value, value);

    db->numRecords++;
}

void searchRecord(Database *db, char *key) {
    int i;

    for (i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            printf("Value: %s\n", db->records[i].value);
            return;
        }
    }

    printf("Record not found\n");
}

void deleteRecord(Database *db, char *key) {
    int i;

    for (i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            strcpy(db->records[i].key, "");
            strcpy(db->records[i].value, "");

            db->numRecords--;

            return;
        }
    }

    printf("Record not found\n");
}

int main() {
    Database db;
    initializeDatabase(&db);

    addRecord(&db, "John", "Doe");
    addRecord(&db, "Jane", "Doe");
    addRecord(&db, "Bob", "Smith");

    searchRecord(&db, "John");
    searchRecord(&db, "Bob");

    deleteRecord(&db, "Jane");

    return 0;
}