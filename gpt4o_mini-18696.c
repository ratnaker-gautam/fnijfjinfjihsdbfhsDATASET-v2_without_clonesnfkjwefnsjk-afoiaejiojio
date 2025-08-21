//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define NAME_LEN 50
#define INDEX_SIZE 256

typedef struct Record {
    int id;
    char name[NAME_LEN];
} Record;

typedef struct Index {
    int id;
    int record_position;
} Index;

Record records[MAX_RECORDS];
Index index_table[INDEX_SIZE];
int record_count = 0;
int index_count = 0;

void initialize_index() {
    for (int i = 0; i < INDEX_SIZE; ++i) {
        index_table[i].id = -1; // Using -1 to indicate unused positions
        index_table[i].record_position = -1;
    }
}

int hash_function(int id) {
    return id % INDEX_SIZE;
}

void add_record(int id, const char *name) {
    if (record_count >= MAX_RECORDS) {
        printf("Maximum record limit reached.\n");
        return;
    }
    records[record_count].id = id;
    strcpy(records[record_count].name, name);

    // Create an index for the record
    int index_position = hash_function(id);
    while (index_table[index_position].id != -1) {
        index_position = (index_position + 1) % INDEX_SIZE; // Linear probing
    }
    index_table[index_position].id = id;
    index_table[index_position].record_position = record_count;

    record_count++;
}

void find_record(int id) {
    int index_position = hash_function(id);
    while (index_table[index_position].id != -1) {
        if (index_table[index_position].id == id) {
            int record_position = index_table[index_position].record_position;
            printf("Record Found - ID: %d, Name: %s\n", records[record_position].id, records[record_position].name);
            return;
        }
        index_position = (index_position + 1) % INDEX_SIZE; // Continue probing
    }
    printf("Record with ID: %d not found.\n", id);
}

void delete_record(int id) {
    int index_position = hash_function(id);
    while (index_table[index_position].id != -1) {
        if (index_table[index_position].id == id) {
            index_table[index_position].id = -1; // Marking as deleted
            index_table[index_position].record_position = -1;
            printf("Record with ID: %d deleted successfully.\n", id);
            return;
        }
        index_position = (index_position + 1) % INDEX_SIZE; // Continue probing
    }
    printf("Record with ID: %d not found for deletion.\n", id);
}

void display_records() {
    printf("\nAll Records:\n");
    for (int i = 0; i < record_count; i++) {
        printf("ID: %d, Name: %s\n", records[i].id, records[i].name);
    }
}

int main() {
    initialize_index();

    // Example usage:
    add_record(1, "Alice");
    add_record(2, "Bob");
    add_record(3, "Charlie");
    
    find_record(2);
    delete_record(2);
    find_record(2);
    
    add_record(4, "David");
    add_record(5, "Eve");
    
    display_records();
    
    return 0;
}