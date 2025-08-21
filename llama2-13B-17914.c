//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 1000
#define MAX_FIELDS 5

typedef struct record {
    char name[50];
    int age;
    float salary;
    char address[100];
} record_t;

typedef struct database {
    record_t records[MAX_RECORDS];
    int count;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        sprintf(db->records[i].name, "Person %d", i);
        db->records[i].age = i % 2 == 0 ? 25 : 35;
        db->records[i].salary = (i % 3 == 0) ? 50000 : 80000;
        strcpy(db->records[i].address, "Somewhere in the world");
    }
    db->count = MAX_RECORDS;
}

void add_record(database_t *db, char *name, int age, float salary, char *address) {
    int i;
    for (i = 0; i < db->count; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            db->records[i].age = age;
            db->records[i].salary = salary;
            strcpy(db->records[i].address, address);
            break;
        }
    }
    if (i == db->count) {
        printf("Record not found\n");
    }
}

void display_records(database_t *db) {
    int i;
    for (i = 0; i < db->count; i++) {
        printf("%d - %s (%d) - %f - %s\n", i, db->records[i].name, db->records[i].age, db->records[i].salary, db->records[i].address);
    }
}

int main() {
    srand(time(NULL));
    database_t db;
    init_database(&db);

    char name[50];
    int age;
    float salary;
    char address[100];

    // Add some records
    add_record(&db, "Alice", 25, 50000, "Somewhere in the world");
    add_record(&db, "Bob", 35, 80000, "Somewhere else");
    add_record(&db, "Charlie", 28, 60000, "Somewhere in the world");

    // Display the records
    display_records(&db);

    // Modify some records
    add_record(&db, "Alice", 30, 70000, "Somewhere else");
    add_record(&db, "Bob", 40, 100000, "Somewhere in the world");

    // Display the modified records
    display_records(&db);

    return 0;
}