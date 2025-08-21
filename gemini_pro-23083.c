//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 100

typedef struct {
    char name[MAX_FIELD_SIZE];
    char address[MAX_FIELD_SIZE];
    char phone[MAX_FIELD_SIZE];
} record;

typedef struct {
    record records[MAX_RECORDS];
    int num_records;
} database;

database db;

void init_database() {
    db.num_records = 0;
}

void add_record(record *r) {
    if (db.num_records < MAX_RECORDS) {
        db.records[db.num_records++] = *r;
    }
}

void print_record(record *r) {
    printf("Name: %s\n", r->name);
    printf("Address: %s\n", r->address);
    printf("Phone: %s\n\n", r->phone);
}

void print_database() {
    for (int i = 0; i < db.num_records; i++) {
        print_record(&db.records[i]);
    }
}

int main() {
    init_database();

    record r1 = {"John Doe", "123 Main Street", "555-1212"};
    add_record(&r1);

    record r2 = {"Jane Doe", "456 Elm Street", "555-1213"};
    add_record(&r2);

    print_database();

    return 0;
}