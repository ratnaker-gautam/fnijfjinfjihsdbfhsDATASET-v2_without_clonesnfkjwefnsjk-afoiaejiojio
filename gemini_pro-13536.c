//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 10
#define MAX_FIELD_LENGTH 100

typedef struct {
    char name[MAX_FIELD_LENGTH];
    char value[MAX_FIELD_LENGTH];
} field;

typedef struct {
    field fields[MAX_FIELDS];
    int num_fields;
} record;

typedef struct {
    record records[MAX_RECORDS];
    int num_records;
} database;

database db;

void init_database() {
    db.num_records = 0;
}

void add_record(char *name, char *value) {
    if (db.num_records >= MAX_RECORDS) {
        printf("Error: database is full.\n");
        return;
    }

    record *r = &db.records[db.num_records++];
    r->num_fields = 0;

    add_field(r, name, value);
}

void add_field(record *r, char *name, char *value) {
    if (r->num_fields >= MAX_FIELDS) {
        printf("Error: record is full.\n");
        return;
    }

    strcpy(r->fields[r->num_fields].name, name);
    strcpy(r->fields[r->num_fields].value, value);
    r->num_fields++;
}

void print_database() {
    for (int i = 0; i < db.num_records; i++) {
        record *r = &db.records[i];
        printf("Record %d:\n", i);
        for (int j = 0; j < r->num_fields; j++) {
            printf("  %s: %s\n", r->fields[j].name, r->fields[j].value);
        }
    }
}

int main() {
    init_database();

    add_record("name", "John Doe");
    add_record("age", "30");
    add_record("occupation", "Software engineer");

    print_database();

    return 0;
}