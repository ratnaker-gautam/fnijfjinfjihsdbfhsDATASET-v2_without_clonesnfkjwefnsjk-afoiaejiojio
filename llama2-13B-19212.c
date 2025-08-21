//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 100
#define RECORD_SIZE 50

typedef struct record {
    char name[20];
    int age;
    char address[30];
} record_t;

typedef struct database {
    record_t records[DATABASE_SIZE];
    int capacity;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->records[i].name[0] = '\0';
        db->records[i].age = 0;
        db->records[i].address[0] = '\0';
    }
    db->capacity = 0;
}

void add_record(database_t *db, char *name, int age, char *address) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        if (strcmp(db->records[i].name, name) > 0) {
            break;
        }
    }
    if (i == db->capacity) {
        printf("Database is full! Sorry, cannot add more records.\n");
        return;
    }
    strcpy(db->records[i].name, name);
    db->records[i].age = age;
    strcpy(db->records[i].address, address);
    db->capacity++;
}

void retrieve_record(database_t *db, char *name) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            printf("Record found! Name: %s, Age: %d, Address: %s\n",
                   db->records[i].name, db->records[i].age, db->records[i].address);
            return;
        }
    }
    printf("Record not found... Sorry :(\n");
}

int main() {
    srand(time(NULL));
    database_t db;
    init_database(&db);

    char name[20];
    int age;
    char address[30];

    for (int i = 0; i < 10; i++) {
        printf("Add record: ");
        scanf("%19s %d %20s", name, &age, address);
        add_record(&db, name, age, address);
    }

    for (int i = 0; i < 10; i++) {
        retrieve_record(&db, name);
    }

    return 0;
}