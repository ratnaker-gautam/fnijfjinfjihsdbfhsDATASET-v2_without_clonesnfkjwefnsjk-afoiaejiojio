//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_RECORD_LENGTH 1000
#define MAX_NUM_RECORDS 1000
#define MAX_NUM_INDEXES 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    int record_index;
} IndexEntry;

typedef struct {
    char data[MAX_RECORD_LENGTH];
} Record;

typedef struct {
    IndexEntry entries[MAX_NUM_INDEXES];
    int num_entries;
} Index;

void init_index(Index* index) {
    index->num_entries = 0;
}

void add_entry_to_index(Index* index, char* key, int record_index) {
    if (index->num_entries >= MAX_NUM_INDEXES) {
        printf("Error: Index is full.\n");
        return;
    }
    strcpy(index->entries[index->num_entries].key, key);
    index->entries[index->num_entries].record_index = record_index;
    index->num_entries++;
}

void print_index(Index* index) {
    printf("Index:\n");
    for (int i = 0; i < index->num_entries; i++) {
        printf("Key: %s, Record Index: %d\n", index->entries[i].key, index->entries[i].record_index);
    }
}

void init_record(Record* record) {
    strcpy(record->data, "");
}

void set_data_in_record(Record* record, char* data) {
    strcpy(record->data, data);
}

char* get_data_from_record(Record* record) {
    return record->data;
}

int main() {
    Index index;
    init_index(&index);

    add_entry_to_index(&index, "John", 0);
    add_entry_to_index(&index, "Jane", 1);
    add_entry_to_index(&index, "Doe", 2);

    print_index(&index);

    Record record;
    init_record(&record);
    set_data_in_record(&record, "John Doe");

    char* data = get_data_from_record(&record);
    printf("Data: %s\n", data);

    return 0;
}