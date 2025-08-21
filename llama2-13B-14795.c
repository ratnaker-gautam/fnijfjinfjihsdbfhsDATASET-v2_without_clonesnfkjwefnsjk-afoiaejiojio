//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: creative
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
    int num_records;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->records[i].name[0] = '\0';
        db->records[i].age = rand() % 50;
        db->records[i].salary = rand() % 10000;
    }
    db->num_records = DATABASE_SIZE;
}

void insert_record(database_t *db, char *name, int age, float salary) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            db->records[i].age = age;
            db->records[i].salary = salary;
            return;
        }
    }
    printf("Record not found. Inserting new record...\n");
    strcpy(db->records[i].name, name);
    db->records[i].age = age;
    db->records[i].salary = salary;
    db->num_records++;
}

void display_records(database_t *db) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        printf("%s %d %f\n", db->records[i].name, db->records[i].age, db->records[i].salary);
    }
}

int main() {
    database_t db;
    init_database(&db);

    char name[20];
    int age;
    float salary;

    printf("Welcome to the database!\n");

    while (1) {
        printf("Enter name: ");
        scanf("%19s", name);
        age = rand() % 50;
        salary = rand() % 10000;

        insert_record(&db, name, age, salary);

        display_records(&db);
    }

    return 0;
}