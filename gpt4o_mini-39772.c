//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
} Record;

typedef struct {
    int id;
    int record_index; // points to the index in records array
} IndexEntry;

typedef struct {
    IndexEntry *entries;
    int size; // number of entries
    int capacity; // allocated capacity
} Index;

Record records[MAX_RECORDS];
Index index_table; // global index

void init_index(Index *index) {
    index->size = 0;
    index->capacity = 10;
    index->entries = (IndexEntry *)malloc(index->capacity * sizeof(IndexEntry));
}

void add_index_entry(Index *index, int id, int record_index) {
    if (index->size == index->capacity) {
        index->capacity *= 2;
        index->entries = realloc(index->entries, index->capacity * sizeof(IndexEntry));
    }
    index->entries[index->size].id = id;
    index->entries[index->size].record_index = record_index;
    index->size++;
}

int search_index(Index *index, int id) {
    for (int i = 0; i < index->size; i++) {
        if (index->entries[i].id == id) {
            return index->entries[i].record_index;
        }
    }
    return -1; // Not found
}

void add_record(int id, const char *name) {
    if (id < 0 || id >= MAX_RECORDS) {
        printf("Record ID must be between 0 and %d\n", MAX_RECORDS-1);
        return;
    }
    records[id].id = id;
    strncpy(records[id].name, name, NAME_LENGTH);
    add_index_entry(&index_table, id, id);
}

void display_records() {
    printf("ID\tName\n");
    printf("--------------------\n");
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].id != -1) {
            printf("%d\t%s\n", records[i].id, records[i].name);
        }
    }
}

void create_database() {
    // Initialize records as empty
    for (int i = 0; i < MAX_RECORDS; i++) {
        records[i].id = -1; // Mark all records as empty initially
    }
    init_index(&index_table);
}

void search_and_display(int id) {
    int index_position = search_index(&index_table, id);
    if (index_position == -1) {
        printf("Record with ID %d not found.\n", id);
    } else {
        printf("Found record: ID %d, Name: %s\n", records[index_position].id, records[index_position].name);
    }
}

void free_memory() {
    free(index_table.entries);
}

int main() {
    create_database();
    
    int choice, id;
    char name[NAME_LENGTH];

    while (1) {
        printf("\n1. Add Record\n2. Search Record\n3. Display All Records\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter ID (0-%d): ", MAX_RECORDS - 1);
                scanf("%d", &id);
                printf("Enter Name: ");
                scanf("%s", name);
                add_record(id, name);
                break;

            case 2:
                printf("Enter the ID to search: ");
                scanf("%d", &id);
                search_and_display(id);
                break;

            case 3:
                display_records();
                break;

            case 4:
                free_memory();
                exit(0);

            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}