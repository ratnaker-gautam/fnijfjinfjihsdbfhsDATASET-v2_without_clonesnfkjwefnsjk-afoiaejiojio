//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100
#define MAX_NUM_KEYS 10
#define MAX_KEY_LENGTH 20

typedef struct {
    char key[MAX_STRING_LENGTH];
    int value;
} record;

typedef struct {
    record records[MAX_NUM_KEYS];
    int num_records;
} database;

void initialize_database(database *db) {
    db->num_records = 0;
}

int add_record(database *db, char *key, int value) {
    if (db->num_records >= MAX_NUM_KEYS) {
        printf("Error: database is full.\n");
        return -1;
    }
    strncpy(db->records[db->num_records].key, key, MAX_STRING_LENGTH - 1);
    db->records[db->num_records].value = value;
    db->num_records++;
    return 0;
}

int search_record(database *db, char *key) {
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            printf("Record found: key = %s, value = %d\n", db->records[i].key, db->records[i].value);
            return 0;
        }
    }
    printf("Record not found.\n");
    return -1;
}

void delete_record(database *db, char *key) {
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            for (int j = i; j < db->num_records - 1; j++) {
                strcpy(db->records[j].key, db->records[j + 1].key);
                db->records[j].value = db->records[j + 1].value;
            }
            db->num_records--;
            return;
        }
    }
}

int main() {
    database db;
    initialize_database(&db);
    add_record(&db, "apple", 1);
    add_record(&db, "banana", 2);
    add_record(&db, "cherry", 3);
    add_record(&db, "date", 4);
    add_record(&db, "elderberry", 5);
    add_record(&db, "fig", 6);
    add_record(&db, "grape", 7);
    add_record(&db, "honeydew", 8);
    add_record(&db, "kiwi", 9);
    add_record(&db, "lemon", 10);
    search_record(&db, "banana");
    delete_record(&db, "date");
    search_record(&db, "date");
    return 0;
}