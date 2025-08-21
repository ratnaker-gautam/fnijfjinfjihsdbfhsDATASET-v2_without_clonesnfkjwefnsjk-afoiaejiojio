//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RECORDS 1000
#define MAX_INDEX_ENTRIES 10000

typedef struct {
    int id;
    char name[256];
    char address[256];
    char phone[256];
} record_t;

typedef struct {
    int id;
    int offset;
} index_entry_t;

record_t records[MAX_RECORDS];
index_entry_t index_entries[MAX_INDEX_ENTRIES];

int num_records = 0;
int num_index_entries = 0;

void add_record(record_t *record) {
    records[num_records++] = *record;
}

void add_index_entry(index_entry_t *index_entry) {
    index_entries[num_index_entries++] = *index_entry;
}

void print_records() {
    for (int i = 0; i < num_records; i++) {
        printf("%d %s %s %s\n", records[i].id, records[i].name, records[i].address, records[i].phone);
    }
}

void print_index_entries() {
    for (int i = 0; i < num_index_entries; i++) {
        printf("%d %d\n", index_entries[i].id, index_entries[i].offset);
    }
}

int main() {
    // Create some records
    record_t record1 = {1, "John Doe", "123 Main Street", "555-1212"};
    record_t record2 = {2, "Jane Doe", "456 Elm Street", "555-1213"};
    record_t record3 = {3, "John Smith", "789 Oak Street", "555-1214"};
    add_record(&record1);
    add_record(&record2);
    add_record(&record3);

    // Create some index entries
    index_entry_t index_entry1 = {1, 0};
    index_entry_t index_entry2 = {2, sizeof(record_t)};
    index_entry_t index_entry3 = {3, sizeof(record_t) * 2};
    add_index_entry(&index_entry1);
    add_index_entry(&index_entry2);
    add_index_entry(&index_entry3);

    // Print the records
    print_records();

    // Print the index entries
    print_index_entries();

    return 0;
}