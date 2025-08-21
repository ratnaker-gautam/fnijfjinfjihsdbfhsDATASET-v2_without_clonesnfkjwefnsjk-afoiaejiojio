//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_FIELD_SIZE 50
#define MAX_NUM_FIELDS 10

typedef struct {
    char *field_names[MAX_NUM_FIELDS];
    int num_fields;
    int num_records;
    char data[MAX_RECORDS][MAX_FIELD_SIZE];
} Database;

void init_database(Database *db) {
    db->num_fields = 0;
    db->num_records = 0;
    for (int i = 0; i < MAX_NUM_FIELDS; i++) {
        db->field_names[i] = NULL;
    }
}

void add_field(Database *db, char *field_name) {
    if (db->num_fields >= MAX_NUM_FIELDS) {
        printf("Error: Maximum number of fields reached.\n");
        return;
    }
    db->field_names[db->num_fields] = strdup(field_name);
    db->num_fields++;
}

void add_record(Database *db, char *record_data) {
    if (db->num_records >= MAX_RECORDS) {
        printf("Error: Maximum number of records reached.\n");
        return;
    }
    strcpy(db->data[db->num_records], record_data);
    db->num_records++;
}

void print_database(Database *db) {
    for (int i = 0; i < db->num_records; i++) {
        for (int j = 0; j < db->num_fields; j++) {
            printf("%s ", db->data[i]);
        }
        printf("\n");
    }
}

void main() {
    Database db;
    init_database(&db);
    add_field(&db, "Name");
    add_field(&db, "Age");
    add_field(&db, "Gender");
    add_record(&db, "John Doe 25 Male");
    add_record(&db, "Jane Doe 30 Female");
    print_database(&db);
}