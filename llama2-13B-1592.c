//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: brave
// brave_database.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 5

typedef struct record {
    char name[50];
    int age;
    float salary;
} record_t;

typedef struct database {
    record_t records[MAX_RECORDS];
    int num_records;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        db->records[i].name[0] = 'A';
        db->records[i].age = 25 + i % 5;
        db->records[i].salary = 50000 + i % 2;
    }
    db->num_records = MAX_RECORDS;
}

void add_record(database_t *db, char *name, int age, float salary) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].name, name) > 0) {
            break;
        }
    }
    if (i == db->num_records) {
        printf("Record already exists! Ignoring add request... \n");
        return;
    }
    strcpy(db->records[i].name, name);
    db->records[i].age = age;
    db->records[i].salary = salary;
    db->num_records++;
}

void display_records(database_t *db) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        printf("%d. %s (%d) - %f\n", i + 1, db->records[i].name, db->records[i].age, db->records[i].salary);
    }
}

int main() {
    database_t db;
    init_database(&db);

    add_record(&db, "Alice", 25, 50000);
    add_record(&db, "Bob", 30, 60000);
    add_record(&db, "Charlie", 35, 70000);

    display_records(&db);

    return 0;
}