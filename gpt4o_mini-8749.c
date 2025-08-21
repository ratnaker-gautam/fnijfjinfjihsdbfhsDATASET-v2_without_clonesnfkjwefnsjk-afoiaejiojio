//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

void initializeDatabase(Database *db) {
    db->count = 0;
}

void addRecord(Database *db, int id, const char *name, const char *phone) {
    if (db->count >= MAX_RECORDS) {
        printf("Database is full. Cannot add more records.\n");
        return;
    }
    db->records[db->count].id = id;
    strncpy(db->records[db->count].name, name, MAX_NAME_LENGTH);
    strncpy(db->records[db->count].phone, phone, MAX_PHONE_LENGTH);
    db->count++;
}

int compare(const void *a, const void *b) {
    Record *recA = (Record *)a;
    Record *recB = (Record *)b;
    return strcmp(recA->name, recB->name);
}

void sortDatabase(Database *db) {
    qsort(db->records, db->count, sizeof(Record), compare);
}

void searchByName(Database *db, const char *name) {
    int found = 0;
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            printf("Record Found: ID: %d, Name: %s, Phone: %s\n",
                   db->records[i].id, db->records[i].name, db->records[i].phone);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Record with Name '%s' not found.\n", name);
    }
}

void displayRecords(Database *db) {
    printf("Database Records:\n");
    for (int i = 0; i < db->count; i++) {
        printf("ID: %d, Name: %s, Phone: %s\n", 
               db->records[i].id, db->records[i].name, db->records[i].phone);
    }
}

int main() {
    Database db;
    initializeDatabase(&db);

    addRecord(&db, 1, "Alice Johnson", "123-456-7890");
    addRecord(&db, 2, "Bob Smith", "987-654-3210");
    addRecord(&db, 3, "Charlie Brown", "555-555-5555");
    addRecord(&db, 4, "David Wilson", "444-444-4444");
    addRecord(&db, 5, "Eve Adams", "222-222-2222");

    printf("Before Sorting:\n");
    displayRecords(&db);
    
    sortDatabase(&db);
    
    printf("\nAfter Sorting by Name:\n");
    displayRecords(&db);

    searchByName(&db, "Charlie Brown");
    searchByName(&db, "John Doe");

    return 0;
}