//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 50
#define MAX_DATA_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char data[MAX_DATA_LENGTH];
} Record;

typedef struct {
    Record records[MAX_DATA_LENGTH];
    int numRecords;
    int numKeys;
    int numValues;
} Database;

void initDatabase(Database* db) {
    db->numRecords = 0;
    db->numKeys = 0;
    db->numValues = 0;
}

int addRecord(Database* db, char* key, char* data) {
    Record* record = &db->records[db->numRecords];
    strncpy(record->key, key, MAX_KEY_LENGTH);
    strncpy(record->data, data, MAX_DATA_LENGTH);
    db->numRecords++;
    db->numKeys++;
    db->numValues++;
    return 0;
}

int searchRecord(Database* db, char* key, char** data) {
    int i, j;
    for (i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            *data = db->records[i].data;
            return 0;
        }
    }
    return -1;
}

int deleteRecord(Database* db, char* key) {
    int i;
    for (i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            db->numRecords--;
            db->numKeys--;
            db->numValues--;
            return 0;
        }
    }
    return -1;
}

int printDatabase(Database* db) {
    int i;
    for (i = 0; i < db->numRecords; i++) {
        printf("Key: %s\nData: %s\n\n", db->records[i].key, db->records[i].data);
    }
    return 0;
}

int main() {
    Database db;
    initDatabase(&db);
    addRecord(&db, "Name", "John");
    addRecord(&db, "Age", "30");
    addRecord(&db, "City", "New York");
    printDatabase(&db);
    char* data;
    searchRecord(&db, "Age", &data);
    printf("Data: %s\n", data);
    deleteRecord(&db, "Age");
    printDatabase(&db);
    return 0;
}