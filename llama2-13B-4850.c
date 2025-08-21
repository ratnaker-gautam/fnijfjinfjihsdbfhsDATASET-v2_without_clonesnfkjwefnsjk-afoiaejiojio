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
    char address[40];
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
        db->records[i].address[0] = 'a' + (rand() % 26);
    }
    db->capacity = DATABASE_SIZE;
}

void add_record(database_t *db, char *name, int age, char *address) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        if (strcmp(db->records[i].name, name) > 0) {
            break;
        }
    }
    if (i == db->capacity) {
        printf("Database is full! (%d/%d)\n", i, db->capacity);
        return;
    }
    strcpy(db->records[i].name, name);
    db->records[i].age = age;
    strcpy(db->records[i].address, address);
    db->capacity++;
}

void display_records(database_t *db) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        printf("%d. %s (%d) %s\n", i + 1, db->records[i].name, db->records[i].age, db->records[i].address);
    }
}

int main() {
    database_t db;
    char name[20];
    int age;
    char address[40];

    srand(time(NULL));

    init_database(&db);

    printf("Welcome to the database! (%d records)\n", db.capacity);

    while (1) {
        printf("Add a record (name/age/address): ");
        fgets(name, 20, stdin);
        age = atoi(name);
        printf("Address: ");
        fgets(address, 40, stdin);

        add_record(&db, name, age, address);

        display_records(&db);

        printf("Add another record? (y/n): ");
        char ch = getchar();
        if (ch == 'n') {
            break;
        }
    }

    return 0;
}