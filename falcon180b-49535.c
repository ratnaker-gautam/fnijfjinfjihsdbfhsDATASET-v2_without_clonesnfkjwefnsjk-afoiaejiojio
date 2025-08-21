//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_NUM_INDEXES 100
#define MAX_NUM_ENTRIES 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int num_indexes;
    int indexes[MAX_NUM_INDEXES];
    int num_entries;
    int entries[MAX_NUM_ENTRIES];
} Database;

int create_database(Database *db) {
    db->num_indexes = 0;
    db->num_entries = 0;
    return 0;
}

int add_index(Database *db, int index) {
    if (db->num_indexes >= MAX_NUM_INDEXES) {
        printf("Error: Maximum number of indexes reached.\n");
        return -1;
    }
    db->indexes[db->num_indexes++] = index;
    return 0;
}

int add_entry(Database *db, int entry) {
    if (db->num_entries >= MAX_NUM_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return -1;
    }
    db->entries[db->num_entries++] = entry;
    return 0;
}

int search_index(Database *db, int index) {
    for (int i = 0; i < db->num_indexes; i++) {
        if (db->indexes[i] == index) {
            return i;
        }
    }
    return -1;
}

int search_entry(Database *db, int index) {
    for (int i = 0; i < db->num_entries; i++) {
        if (db->entries[i] == index) {
            return i;
        }
    }
    return -1;
}

int main() {
    Database db;
    create_database(&db);
    add_index(&db, 1);
    add_index(&db, 2);
    add_entry(&db, 1);
    add_entry(&db, 2);
    int index1 = search_index(&db, 1);
    int index2 = search_entry(&db, 2);
    printf("Index 1: %d\n", index1);
    printf("Index 2: %d\n", index2);
    return 0;
}