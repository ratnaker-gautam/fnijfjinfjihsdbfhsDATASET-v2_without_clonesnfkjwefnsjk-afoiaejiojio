//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 100
#define MAX_RECORD_SIZE 256

typedef struct record {
    char name[MAX_RECORD_SIZE];
    int age;
} record_t;

typedef struct database {
    record_t records[DATABASE_SIZE];
    int num_records;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->records[i].name[0] = '\0';
        db->records[i].age = 0;
    }
    db->num_records = 0;
}

void add_record(database_t *db, char *name, int age) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            db->records[i].age = age;
            return;
        }
    }
    if (db->num_records == DATABASE_SIZE) {
        printf("Database is full, cannot add more records!\n");
        return;
    }
    strcpy(db->records[db->num_records].name, name);
    db->records[db->num_records].age = age;
    db->num_records++;
}

void print_database(database_t *db) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        printf("%s %d\n", db->records[i].name, db->records[i].age);
    }
}

int main() {
    database_t db;
    init_database(&db);

    char name[MAX_RECORD_SIZE];
    int age;

    printf("Welcome to the brave database! Please enter a name and age:\n");
    scanf("%s %d", name, &age);

    add_record(&db, name, age);

    print_database(&db);

    return 0;
}