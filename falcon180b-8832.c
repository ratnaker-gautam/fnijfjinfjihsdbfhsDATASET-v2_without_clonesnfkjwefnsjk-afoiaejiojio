//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[1000];
    int numRecords;
} Database;

Database* createDatabase() {
    Database* db = (Database*) malloc(sizeof(Database));
    db->numRecords = 0;
    return db;
}

void addRecord(Database* db, char* key, char* value) {
    if (db->numRecords >= 1000) {
        printf("Error: Database is full.\n");
        return;
    }
    strcpy(db->records[db->numRecords].key, key);
    strcpy(db->records[db->numRecords].value, value);
    db->numRecords++;
}

void searchRecord(Database* db, char* key) {
    int i;
    for (i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            printf("Value for key '%s': %s\n", key, db->records[i].value);
            return;
        }
    }
    printf("No record found for key '%s'.\n", key);
}

void deleteRecord(Database* db, char* key) {
    int i;
    for (i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            memset(db->records[i].key, 0, MAX_KEY_LENGTH);
            memset(db->records[i].value, 0, MAX_VALUE_LENGTH);
            db->numRecords--;
            return;
        }
    }
    printf("No record found for key '%s'.\n", key);
}

int main() {
    Database* db = createDatabase();
    addRecord(db, "John", "Doe");
    addRecord(db, "Jane", "Doe");
    searchRecord(db, "John");
    deleteRecord(db, "John");
    return 0;
}