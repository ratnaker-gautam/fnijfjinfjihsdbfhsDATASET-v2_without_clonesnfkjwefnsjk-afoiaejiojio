//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_NUM_KEYS];
    int num_keys;
} Database;

void initialize_database(Database* db) {
    db->num_keys = 0;
}

int compare_keys(const void* a, const void* b) {
    const char* key_a = ((const Record*)a)->key;
    const char* key_b = ((const Record*)b)->key;

    return strcmp(key_a, key_b);
}

void insert_record(Database* db, const char* key, const char* value) {
    if (db->num_keys >= MAX_NUM_KEYS) {
        printf("Error: Database is full.\n");
        return;
    }

    Record* new_record = &db->records[db->num_keys];
    strcpy(new_record->key, key);
    strcpy(new_record->value, value);

    db->num_keys++;
}

void search_record(const Database* db, const char* key, char* value_buffer, int* value_length) {
    Record* record = bsearch(key, db->records, db->num_keys, sizeof(Record), compare_keys);

    if (record == NULL) {
        printf("Record not found.\n");
        return;
    }

    strcpy(value_buffer, record->value);
    *value_length = strlen(record->value);
}

int main() {
    Database db;
    initialize_database(&db);

    insert_record(&db, "John Doe", "123 Main St.");
    insert_record(&db, "Jane Smith", "456 Elm St.");

    char value_buffer[MAX_VALUE_LENGTH];
    int value_length;

    search_record(&db, "John Doe", value_buffer, &value_length);
    printf("John Doe lives at %.*s\n", value_length, value_buffer);

    search_record(&db, "Jane Smith", value_buffer, &value_length);
    printf("Jane Smith lives at %.*s\n", value_length, value_buffer);

    return 0;
}