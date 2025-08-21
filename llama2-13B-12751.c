//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define RECORD_SIZE 50

typedef struct record {
    char name[20];
    int age;
    float salary;
} record_t;

typedef struct database {
    record_t records[DATABASE_SIZE];
    int capacity;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->records[i].name[0] = 'A' + (rand() % 26);
        db->records[i].age = (rand() % 100) + 1;
        db->records[i].salary = (rand() % 10000) + 1;
    }
    db->capacity = DATABASE_SIZE;
}

void add_record(database_t *db, char *name, int age, float salary) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (db->records[i].name[0] == '\0') {
            break;
        }
    }
    if (i == DATABASE_SIZE) {
        printf("Database is full!\n");
        return;
    }
    strcpy(db->records[i].name, name);
    db->records[i].age = age;
    db->records[i].salary = salary;
    db->capacity--;
}

void print_record(database_t *db, int index) {
    printf("Record %d: Name: %s, Age: %d, Salary: %f\n", index, db->records[index].name, db->records[index].age, db->records[index].salary);
}

int main() {
    database_t db;
    char name[20];
    int age;
    float salary;

    init_database(&db);

    printf("Adding records...\n");
    add_record(&db, "Alice", 25, 5000.0f);
    add_record(&db, "Bob", 35, 10000.0f);
    add_record(&db, "Charlie", 45, 15000.0f);

    printf("Printing records...\n");
    print_record(&db, 0);
    print_record(&db, 1);
    print_record(&db, 2);

    return 0;
}