//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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

int compare_records(const void *a, const void *b) {
    const Record *record_a = (const Record *) a;
    const Record *record_b = (const Record *) b;
    return strcmp(record_a->key, record_b->key);
}

void add_record(Database *db, const char *key, const char *value) {
    if (db->num_keys == MAX_NUM_KEYS) {
        printf("Error: database is full\n");
        return;
    }
    Record record;
    strncpy(record.key, key, MAX_KEY_LENGTH);
    strncpy(record.value, value, MAX_VALUE_LENGTH);
    db->records[db->num_keys++] = record;
    qsort(db->records, db->num_keys, sizeof(Record), compare_records);
}

void print_records(Database *db) {
    for (int i = 0; i < db->num_keys; i++) {
        printf("%s: %s\n", db->records[i].key, db->records[i].value);
    }
}

int main() {
    Database db;
    db.num_keys = 0;
    add_record(&db, "apple", "red");
    add_record(&db, "banana", "yellow");
    add_record(&db, "cherry", "red");
    print_records(&db);
    return 0;
}