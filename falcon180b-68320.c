//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_FIELD_SIZE 50

typedef struct {
    char *fields[MAX_FIELD_SIZE];
    int num_fields;
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int num_records;
} Database;

void init_database(Database *db) {
    db->num_records = 0;
}

int add_record(Database *db, char *fields[], int num_fields) {
    if (db->num_records >= MAX_RECORDS) {
        return -1;
    }

    Record *record = &db->records[db->num_records];
    record->num_fields = num_fields;
    for (int i = 0; i < num_fields; i++) {
        record->fields[i] = strdup(fields[i]);
    }

    db->num_records++;
    return db->num_records - 1;
}

void print_record(Record *record) {
    for (int i = 0; i < record->num_fields; i++) {
        printf("%s ", record->fields[i]);
    }
    printf("\n");
}

int main() {
    Database db;
    init_database(&db);

    char *fields1[] = {"John", "Doe", "25"};
    int num_fields1 = sizeof(fields1) / sizeof(fields1[0]);
    add_record(&db, fields1, num_fields1);

    char *fields2[] = {"Jane", "Doe", "30"};
    int num_fields2 = sizeof(fields2) / sizeof(fields2[0]);
    add_record(&db, fields2, num_fields2);

    for (int i = 0; i < db.num_records; i++) {
        print_record(&db.records[i]);
    }

    return 0;
}