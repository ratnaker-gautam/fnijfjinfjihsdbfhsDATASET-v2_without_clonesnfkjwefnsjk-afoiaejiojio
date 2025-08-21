//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_KEY_LEN 100
#define MAX_VALUE_LEN 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    Record records[MAX_NUM_KEYS];
    int num_records;
} Database;

void init_database(Database *db) {
    db->num_records = 0;
}

bool add_record(Database *db, char *key, char *value) {
    if (db->num_records >= MAX_NUM_KEYS) {
        return false;
    }

    Record *record = &db->records[db->num_records];
    strcpy(record->key, key);
    strcpy(record->value, value);

    db->num_records++;

    return true;
}

bool search_record(Database *db, char *key, char *value) {
    for (int i = 0; i < db->num_records; i++) {
        Record *record = &db->records[i];

        if (strcmp(record->key, key) == 0) {
            strcpy(value, record->value);
            return true;
        }
    }

    return false;
}

int main() {
    Database db;
    init_database(&db);

    add_record(&db, "John", "123 Main St");
    add_record(&db, "Jane", "456 Maple Ave");

    char value[MAX_VALUE_LEN];
    search_record(&db, "John", value);
    printf("John's address is %s\n", value);

    search_record(&db, "Bob", value);
    if (value[0] == '\0') {
        printf("Bob not found\n");
    }

    return 0;
}