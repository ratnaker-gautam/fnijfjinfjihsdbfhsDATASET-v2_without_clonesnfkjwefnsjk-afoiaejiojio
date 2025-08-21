//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 200
#define MAX_NUM_KEYS 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_NUM_KEYS];
    int numRecords;
} Database;

void initDatabase(Database *db) {
    db->numRecords = 0;
}

int addRecord(Database *db, char *key, char *value) {
    if (db->numRecords >= MAX_NUM_KEYS) {
        printf("Error: database is full\n");
        return -1;
    }

    Record *rec = &db->records[db->numRecords];
    strcpy(rec->key, key);
    strcpy(rec->value, value);

    db->numRecords++;
    return 0;
}

int searchRecord(Database *db, char *key) {
    for (int i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            printf("%s = %s\n", key, db->records[i].value);
            return 0;
        }
    }

    printf("Key not found\n");
    return -1;
}

int main() {
    Database db;
    initDatabase(&db);

    addRecord(&db, "name", "John");
    addRecord(&db, "age", "30");
    addRecord(&db, "city", "New York");

    searchRecord(&db, "name");
    searchRecord(&db, "age");
    searchRecord(&db, "city");

    return 0;
}