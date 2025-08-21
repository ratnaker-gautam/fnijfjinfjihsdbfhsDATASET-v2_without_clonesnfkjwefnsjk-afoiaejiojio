//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_COLUMNS 10
#define MAX_COLUMN_SIZE 50

typedef struct {
    char *data[MAX_COLUMNS];
    int column_count;
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int record_count;
} Database;

void create_database(Database *db) {
    db->record_count = 0;
    for (int i = 0; i < MAX_RECORDS; i++) {
        db->records[i].column_count = 0;
        for (int j = 0; j < MAX_COLUMNS; j++) {
            db->records[i].data[j] = NULL;
        }
    }
}

void create_record(Record *record) {
    record->column_count = 0;
    for (int i = 0; i < MAX_COLUMNS; i++) {
        record->data[i] = NULL;
    }
}

void add_column(Record *record, char *value) {
    if (record->column_count >= MAX_COLUMNS) {
        printf("Error: Maximum number of columns reached.\n");
        return;
    }
    record->data[record->column_count] = strdup(value);
    record->column_count++;
}

void add_record(Database *db) {
    if (db->record_count >= MAX_RECORDS) {
        printf("Error: Maximum number of records reached.\n");
        return;
    }
    create_record(&db->records[db->record_count]);
    db->record_count++;
}

void print_record(Record *record) {
    for (int i = 0; i < record->column_count; i++) {
        printf("%s\t", record->data[i]);
    }
    printf("\n");
}

void print_database(Database *db) {
    for (int i = 0; i < db->record_count; i++) {
        print_record(&db->records[i]);
    }
}

int main() {
    Database db;
    create_database(&db);

    add_record(&db);
    add_column(&db.records[0], "Name");
    add_column(&db.records[0], "Age");
    add_column(&db.records[0], "Gender");

    add_record(&db);
    add_column(&db.records[1], "Address");
    add_column(&db.records[1], "City");
    add_column(&db.records[1], "State");

    print_database(&db);

    return 0;
}