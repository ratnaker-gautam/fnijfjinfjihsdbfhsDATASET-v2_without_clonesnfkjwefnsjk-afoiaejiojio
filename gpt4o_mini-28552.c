//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_STRING_LENGTH 50

typedef struct {
    int id;
    char name[MAX_STRING_LENGTH];
    char description[MAX_STRING_LENGTH];
} DatabaseEntry;

typedef struct {
    DatabaseEntry entries[MAX_ENTRIES];
    int count;
} Database;

void initDatabase(Database *db) {
    db->count = 0;
}

int addEntry(Database *db, int id, const char *name, const char *description) {
    if (db->count >= MAX_ENTRIES) {
        printf("Database is full!\n");
        return -1;
    }
    db->entries[db->count].id = id;
    strncpy(db->entries[db->count].name, name, MAX_STRING_LENGTH);
    strncpy(db->entries[db->count].description, description, MAX_STRING_LENGTH);
    db->count++;
    return 0;
}

void sortEntries(Database *db) {
    for (int i = 0; i < db->count - 1; i++) {
        for (int j = 0; j < db->count - i - 1; j++) {
            if (db->entries[j].id > db->entries[j + 1].id) {
                DatabaseEntry temp = db->entries[j];
                db->entries[j] = db->entries[j + 1];
                db->entries[j + 1] = temp;
            }
        }
    }
}

int binarySearch(Database *db, int id) {
    int left = 0;
    int right = db->count - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (db->entries[mid].id == id) {
            return mid;
        }
        if (db->entries[mid].id < id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1; // not found
}

void queryEntry(Database *db, int id) {
    int index = binarySearch(db, id);
    if (index != -1) {
        printf("Entry found: [ID: %d, Name: %s, Description: %s]\n",
               db->entries[index].id,
               db->entries[index].name,
               db->entries[index].description);
    } else {
        printf("Entry with ID %d not found.\n", id);
    }
}

void displayDatabase(Database *db) {
    printf("Current Database Entries:\n");
    for (int i = 0; i < db->count; i++) {
        printf("[ID: %d, Name: %s, Description: %s]\n",
               db->entries[i].id,
               db->entries[i].name,
               db->entries[i].description);
    }
}

int main() {
    Database db;
    initDatabase(&db);

    addEntry(&db, 3, "Item Three", "This is the third item.");
    addEntry(&db, 1, "Item One", "This is the first item.");
    addEntry(&db, 2, "Item Two", "This is the second item.");

    printf("Before sorting:\n");
    displayDatabase(&db);

    sortEntries(&db);

    printf("After sorting:\n");
    displayDatabase(&db);

    int queryId = 2;
    printf("Querying for Entry with ID %d:\n", queryId);
    queryEntry(&db, queryId);

    queryId = 5;
    printf("Querying for Entry with ID %d:\n", queryId);
    queryEntry(&db, queryId);

    return 0;
}