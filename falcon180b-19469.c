//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 50
#define MAX_VALUE_LEN 100
#define MAX_INDEX_LEN 100
#define MAX_INDEX_KEYS 10

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    char index_key[MAX_INDEX_KEYS][MAX_KEY_LEN];
    int index_key_len[MAX_INDEX_KEYS];
    Record* records[MAX_INDEX_KEYS];
    int num_records;
} Index;

void create_index(Index* index, char* index_key) {
    strcpy(index->index_key[0], index_key);
    index->index_key_len[0] = strlen(index_key);
    index->num_records = 0;
}

void add_record(Index* index, Record* record) {
    for(int i=0; i<index->num_records; i++) {
        if(strcmp(index->records[i]->key, record->key) == 0) {
            // Record already exists, update value
            strcpy(index->records[i]->value, record->value);
            return;
        }
    }
    // Record does not exist, add to index
    index->records[index->num_records++] = record;
    strcpy(index->index_key[index->num_records], record->key);
    index->index_key_len[index->num_records] = strlen(record->key);
}

void search_index(Index* index, char* search_key) {
    for(int i=0; i<index->num_records; i++) {
        if(strcmp(index->records[i]->key, search_key) == 0) {
            printf("Found record: %s\n", index->records[i]->value);
            return;
        }
    }
    printf("Record not found.\n");
}

int main() {
    Index index;
    create_index(&index, "Name");
    Record record1 = {"John", "Doe"};
    Record record2 = {"Jane", "Doe"};
    add_record(&index, &record1);
    add_record(&index, &record2);
    search_index(&index, "Doe");
    return 0;
}