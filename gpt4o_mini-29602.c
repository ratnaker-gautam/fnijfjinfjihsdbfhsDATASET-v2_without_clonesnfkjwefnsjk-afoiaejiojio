//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 50
#define MAX_INDEX_LENGTH 100

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
} Record;

typedef struct {
    int record_id;
    int index_position;
} Index;

typedef struct {
    Record records[MAX_RECORDS];
    Index index[MAX_RECORDS];
    int record_count;
    int index_count;
} Database;

void initialize_database(Database* db) {
    db->record_count = 0;
    db->index_count = 0;
}

int add_record(Database* db, const char* name) {
    if (db->record_count >= MAX_RECORDS) {
        printf("Database is full! Cannot add more records.\n");
        return -1;
    }
    Record new_record;
    new_record.id = db->record_count + 1; // Simple sequential ID
    strncpy(new_record.name, name, MAX_NAME_LENGTH);
    
    db->records[db->record_count] = new_record;
    db->index[db->index_count].record_id = new_record.id;
    db->index[db->index_count].index_position = db->record_count;
    
    db->record_count++;
    db->index_count++;
    
    printf("Record added: ID=%d, Name=%s\n", new_record.id, new_record.name);
    return new_record.id;
}

Record* search_record(Database* db, int id) {
    for (int i = 0; i < db->index_count; i++) {
        if (db->index[i].record_id == id) {
            return &db->records[db->index[i].index_position];
        }
    }
    return NULL;
}

void display_all_records(Database* db) {
    printf("All Records:\n");
    for (int i = 0; i < db->record_count; i++) {
        printf("ID=%d, Name=%s\n", db->records[i].id, db->records[i].name);
    }
}

void display_index(Database* db) {
    printf("Index:\n");
    for (int i = 0; i < db->index_count; i++) {
        printf("Record ID=%d, Position=%d\n", db->index[i].record_id, db->index[i].index_position);
    }
}

int main() {
    Database db;
    initialize_database(&db);

    add_record(&db, "Alice");
    add_record(&db, "Bob");
    add_record(&db, "Charlie");
    
    display_all_records(&db);
    display_index(&db);
    
    int search_id = 2;
    Record* found_record = search_record(&db, search_id);
    if (found_record) {
        printf("Record found: ID=%d, Name=%s\n", found_record->id, found_record->name);
    } else {
        printf("Record with ID=%d not found.\n", search_id);
    }

    return 0;
}