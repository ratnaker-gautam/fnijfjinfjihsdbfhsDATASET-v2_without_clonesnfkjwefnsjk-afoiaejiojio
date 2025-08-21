//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_FIELDS 10
#define MAX_FIELD_SIZE 100

typedef struct {
    char name[MAX_FIELD_SIZE];
    char type[MAX_FIELD_SIZE];
    int size;
} field_t;

typedef struct {
    field_t fields[MAX_FIELDS];
    int num_fields;
} schema_t;

typedef struct {
    void *data[MAX_FIELDS];
} record_t;

typedef struct {
    schema_t schema;
    record_t records[MAX_RECORDS];
    int num_records;
} database_t;

database_t *create_database(schema_t schema) {
    database_t *db = malloc(sizeof(database_t));
    db->schema = schema;
    db->num_records = 0;
    return db;
}

void add_record(database_t *db, record_t record) {
    db->records[db->num_records++] = record;
}

void print_database(database_t *db) {
    for (int i = 0; i < db->num_records; i++) {
        record_t record = db->records[i];
        for (int j = 0; j < db->schema.num_fields; j++) {
            field_t field = db->schema.fields[j];
            printf("%s: %s\n", field.name, (char *)record.data[j]);
        }
    }
}

int main() {
    schema_t schema;
    schema.num_fields = 3;
    strcpy(schema.fields[0].name, "name");
    strcpy(schema.fields[0].type, "string");
    schema.fields[0].size = MAX_FIELD_SIZE;
    strcpy(schema.fields[1].name, "age");
    strcpy(schema.fields[1].type, "int");
    schema.fields[1].size = sizeof(int);
    strcpy(schema.fields[2].name, "salary");
    strcpy(schema.fields[2].type, "float");
    schema.fields[2].size = sizeof(float);

    database_t *db = create_database(schema);

    record_t record1;
    strcpy((char *)record1.data[0], "John Doe");
    *(int *)record1.data[1] = 30;
    *(float *)record1.data[2] = 100000.0;
    add_record(db, record1);

    record_t record2;
    strcpy((char *)record2.data[0], "Jane Doe");
    *(int *)record2.data[1] = 25;
    *(float *)record2.data[2] = 80000.0;
    add_record(db, record2);

    print_database(db);

    return 0;
}