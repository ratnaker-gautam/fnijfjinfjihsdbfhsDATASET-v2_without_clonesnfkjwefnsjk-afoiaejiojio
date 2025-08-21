//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 10
#define MAX_FIELD_LENGTH 50

typedef struct {
    char *field[MAX_FIELDS];
    int field_length[MAX_FIELDS];
    int num_fields;
} Record;

typedef struct {
    Record record[MAX_RECORDS];
    int num_records;
} Database;

void init_database(Database *db) {
    db->num_records = 0;
}

void add_record(Database *db, Record *record) {
    db->record[db->num_records++] = *record;
}

void print_record(Record *record) {
    int i;
    for (i = 0; i < record->num_fields; i++) {
        printf("%s ", record->field[i]);
    }
    printf("\n");
}

void print_database(Database *db) {
    int i, j;
    for (i = 0; i < db->num_records; i++) {
        printf("Record #%d:\n", i+1);
        for (j = 0; j < db->record[i].num_fields; j++) {
            printf("%s: %s\n", db->record[i].field[j], db->record[i].field[j+db->record[i].field_length[j]]);
        }
        printf("\n");
    }
}

int main() {
    Database db;
    init_database(&db);

    Record record1;
    record1.field[0] = "John";
    record1.field[1] = "Doe";
    record1.field[2] = "25";
    record1.field_length[0] = strlen("John");
    record1.field_length[1] = strlen("Doe");
    record1.field_length[2] = strlen("25");
    record1.num_fields = 3;

    Record record2;
    record2.field[0] = "Jane";
    record2.field[1] = "Doe";
    record2.field[2] = "30";
    record2.field[3] = "Female";
    record2.field_length[0] = strlen("Jane");
    record2.field_length[1] = strlen("Doe");
    record2.field_length[2] = strlen("30");
    record2.field_length[3] = strlen("Female");
    record2.num_fields = 4;

    add_record(&db, &record1);
    add_record(&db, &record2);

    print_database(&db);

    return 0;
}