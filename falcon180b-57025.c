//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_DATA_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char data[MAX_DATA_LENGTH];
} Record;

typedef struct {
    Record *records;
    int num_records;
} Database;

void create_database(Database *db) {
    db->records = malloc(sizeof(Record));
    db->num_records = 0;
}

void add_record(Database *db, char *key, char *data) {
    Record *record = malloc(sizeof(Record));
    strcpy(record->key, key);
    strcpy(record->data, data);
    db->records = realloc(db->records, sizeof(Record) * (db->num_records + 1));
    db->records[db->num_records++] = *record;
    free(record);
}

void search_record(Database *db, char *key, char *data) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            strcpy(data, db->records[i].data);
            return;
        }
    }
}

int main() {
    Database db;
    create_database(&db);

    add_record(&db, "John", "25");
    add_record(&db, "Jane", "30");
    add_record(&db, "Bob", "40");

    char name[MAX_KEY_LENGTH];
    char age[MAX_DATA_LENGTH];

    printf("Search for John's age: ");
    strcpy(name, "John");
    search_record(&db, name, age);
    printf("John's age is %s\n", age);

    printf("Search for Jane's age: ");
    strcpy(name, "Jane");
    search_record(&db, name, age);
    printf("Jane's age is %s\n", age);

    printf("Search for Bob's age: ");
    strcpy(name, "Bob");
    search_record(&db, name, age);
    printf("Bob's age is %s\n", age);

    return 0;
}