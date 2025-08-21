//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 100
#define MAX_VALUE_LEN 1000
#define MAX_INDEX_SIZE 1000
#define MAX_DATABASE_SIZE 10000

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    Record records[MAX_DATABASE_SIZE];
    int numRecords;
} Database;

typedef struct {
    char key[MAX_KEY_LEN];
    int recordIndex;
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_INDEX_SIZE];
    int numEntries;
} Index;

void createDatabase() {
    Database db;
    db.numRecords = 0;
    return;
}

void addRecord(Database* db, char* key, char* value) {
    Record* newRecord = &db->records[db->numRecords];
    strcpy(newRecord->key, key);
    strcpy(newRecord->value, value);
    db->numRecords++;
}

void createIndex(Database* db, char* indexKey) {
    Index* newIndex = &db->records[db->numRecords];
    newIndex->numEntries = 0;
    strcpy(newIndex->entries[0].key, indexKey);
    return;
}

void addIndexEntry(Database* db, char* indexKey, int recordIndex) {
    Index* index = &db->records[db->numRecords - 1];
    IndexEntry* newEntry = &index->entries[index->numEntries];
    strcpy(newEntry->key, indexKey);
    newEntry->recordIndex = recordIndex;
    index->numEntries++;
}

int searchIndex(Database* db, char* indexKey, char* searchKey) {
    Index* index = &db->records[db->numRecords - 1];
    for (int i = 0; i < index->numEntries; i++) {
        if (strcmp(index->entries[i].key, searchKey) == 0) {
            return index->entries[i].recordIndex;
        }
    }
    return -1;
}

int main() {
    Database db;
    createDatabase(&db);

    addRecord(&db, "John Doe", "123 Main St");
    addRecord(&db, "Jane Doe", "456 Oak Ave");

    createIndex(&db, "Main");
    addIndexEntry(&db, "Main", 0);
    addIndexEntry(&db, "Oak", 1);

    int recordIndex = searchIndex(&db, "Main", "123 Main St");
    if (recordIndex!= -1) {
        printf("Record found at index %d\n", recordIndex);
    } else {
        printf("Record not found\n");
    }

    return 0;
}