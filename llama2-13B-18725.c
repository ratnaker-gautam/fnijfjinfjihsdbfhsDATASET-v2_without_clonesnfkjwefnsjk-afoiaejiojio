//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define RECORD_SIZE 10

typedef struct record {
    char name[RECORD_SIZE];
    int age;
} record_t;

typedef struct database {
    record_t records[DATABASE_SIZE];
    int capacity;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->records[i].name[0] = 'A' + (rand() % 26);
        db->records[i].age = rand() % 100;
    }
    db->capacity = DATABASE_SIZE;
}

void insert_record(database_t *db, char *name, int age) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            db->records[i].age = age;
            return;
        }
    }
    printf("Record not found\n");
}

void retrieve_record(database_t *db, char *name) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            printf("Name: %s, Age: %d\n", db->records[i].name, db->records[i].age);
            return;
        }
    }
    printf("Record not found\n");
}

void update_record(database_t *db, char *name, int age) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            db->records[i].age = age;
            return;
        }
    }
    printf("Record not found\n");
}

void delete_record(database_t *db, char *name) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            memset(db->records[i].name, 0, RECORD_SIZE);
            db->records[i].age = 0;
            return;
        }
    }
    printf("Record not found\n");
}

int main() {
    database_t db;
    init_database(&db);

    char name[] = "Alice";
    int age = 25;

    insert_record(&db, name, age);
    retrieve_record(&db, name);
    update_record(&db, name, 30);
    delete_record(&db, name);

    return 0;
}