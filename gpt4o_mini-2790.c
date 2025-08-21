//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LEN 50

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Database;

typedef struct {
    int id;
    int record_index;
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_RECORDS];
    int count;
} Index;

void initialize_database(Database *db) {
    db->count = 0;
}

void add_record(Database *db, int id, const char *name) {
    if (db->count < MAX_RECORDS) {
        db->records[db->count].id = id;
        strncpy(db->records[db->count].name, name, MAX_NAME_LEN);
        db->count++;
    }
}

void initialize_index(Index *index) {
    index->count = 0;
}

void add_index_entry(Index *index, int id, int record_index) {
    if (index->count < MAX_RECORDS) {
        index->entries[index->count].id = id;
        index->entries[index->count].record_index = record_index;
        index->count++;
    }
}

int compare_index_entries(const void *a, const void *b) {
    return ((IndexEntry *)a)->id - ((IndexEntry *)b)->id;
}

void build_index(Database *db, Index *index) {
    for (int i = 0; i < db->count; i++) {
        add_index_entry(index, db->records[i].id, i);
    }
    qsort(index->entries, index->count, sizeof(IndexEntry), compare_index_entries);
}

int search_record_by_id(Index *index, int id) {
    for (int i = 0; i < index->count; i++) {
        if (index->entries[i].id == id) {
            return index->entries[i].record_index;
        }
    }
    return -1; // Not found
}

void display_record(const Record *record) {
    printf("ID: %d, Name: %s\n", record->id, record->name);
}

void display_database(const Database *db) {
    printf("Database Records:\n");
    for (int i = 0; i < db->count; i++) {
        display_record(&db->records[i]);
    }
}

int main() {
    Database db;
    Index index;
    
    initialize_database(&db);
    initialize_index(&index);
    
    // Adding records to the database.
    add_record(&db, 1, "Alice");
    add_record(&db, 3, "Charlie");
    add_record(&db, 2, "Bob");
    add_record(&db, 5, "Eve");
    add_record(&db, 4, "Dave");
    
    // Display current records.
    display_database(&db);
    
    // Build the index based on record IDs.
    build_index(&db, &index);
    
    printf("\nBuilt Index:\n");
    for (int i = 0; i < index.count; i++) {
        printf("Index ID: %d -> Record Index: %d\n", index.entries[i].id, index.entries[i].record_index);
    }
    
    // Search for a record by ID.
    int id_to_search = 3;
    int record_index = search_record_by_id(&index, id_to_search);
    
    if (record_index != -1) {
        printf("\nRecord found:\n");
        display_record(&db.records[record_index]);
    } else {
        printf("\nRecord with ID %d not found!\n", id_to_search);
    }
    
    // Clean up and exit.
    return 0;
}