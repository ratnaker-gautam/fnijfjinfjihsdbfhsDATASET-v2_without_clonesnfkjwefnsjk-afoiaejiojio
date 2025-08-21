//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_KEY_LEN 100
#define MAX_VALUE_LEN 1000
#define MAX_INDEXES 100

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    char index_key[MAX_KEY_LEN];
    int record_id;
} Index;

int num_records = 0;
int num_indexes = 0;
Record records[1000];
Index indexes[MAX_INDEXES];

void add_record(char* key, char* value) {
    Record* r = &records[num_records];
    strcpy(r->key, key);
    strcpy(r->value, value);
    num_records++;
}

void add_index(char* key, int record_id) {
    Index* i = &indexes[num_indexes];
    strcpy(i->index_key, key);
    i->record_id = record_id;
    num_indexes++;
}

int search_index(char* key) {
    for (int i = 0; i < num_indexes; i++) {
        if (strcmp(indexes[i].index_key, key) == 0) {
            return indexes[i].record_id;
        }
    }
    return -1;
}

int main() {
    // Example usage
    add_record("John", "Doe");
    add_record("Jane", "Doe");
    add_index("John", 0);
    add_index("Jane", 1);

    int record_id = search_index("John");
    if (record_id >= 0) {
        printf("Record found with ID %d\n", record_id);
    } else {
        printf("Record not found\n");
    }

    return 0;
}