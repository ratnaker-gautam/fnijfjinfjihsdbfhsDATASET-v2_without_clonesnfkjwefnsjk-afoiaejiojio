//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_LEN 20

typedef struct {
    char fields[5][MAX_FIELD_LEN];
} record;

typedef struct {
    record records[MAX_RECORDS];
    int num_records;
} database;

database db;

void init_database() {
    db.num_records = 0;
}

void add_record(char *field1, char *field2, char *field3, char *field4, char *field5) {
    if (db.num_records == MAX_RECORDS) {
        printf("Database is full\n");
        return;
    }

    strcpy(db.records[db.num_records].fields[0], field1);
    strcpy(db.records[db.num_records].fields[1], field2);
    strcpy(db.records[db.num_records].fields[2], field3);
    strcpy(db.records[db.num_records].fields[3], field4);
    strcpy(db.records[db.num_records].fields[4], field5);

    db.num_records++;
}

void print_database() {
    for (int i = 0; i < db.num_records; i++) {
        printf("%s %s %s %s %s\n", 
            db.records[i].fields[0], 
            db.records[i].fields[1], 
            db.records[i].fields[2], 
            db.records[i].fields[3], 
            db.records[i].fields[4]);
    }
}

int main() {
    init_database();

    add_record("John", "Doe", "123 Main Street", "Anytown", "CA");
    add_record("Jane", "Doe", "456 Elm Street", "Anytown", "CA");
    add_record("John", "Smith", "789 Oak Street", "Anytown", "CA");

    print_database();

    return 0;
}