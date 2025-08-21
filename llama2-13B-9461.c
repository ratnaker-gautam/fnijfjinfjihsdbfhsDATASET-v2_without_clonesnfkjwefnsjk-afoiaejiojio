//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DB_SIZE 1000
#define MAX_RECORD_SIZE 256

typedef struct record {
    char name[MAX_RECORD_SIZE];
    int age;
} record_t;

typedef struct database {
    record_t records[DB_SIZE];
    int top;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < DB_SIZE; i++) {
        db->records[i].name[0] = '\0';
        db->records[i].age = rand() % 100;
    }
    db->top = 0;
}

void add_record(database_t *db, char *name, int age) {
    int i;
    for (i = 0; i < db->top; i++) {
        if (strcmp(db->records[i].name, name) > 0) {
            break;
        }
    }
    if (i == db->top) {
        // If the record is not already in the database, add it
        strcpy(db->records[i].name, name);
        db->records[i].age = age;
        db->top++;
    }
}

void print_database(database_t *db) {
    int i;
    for (i = 0; i < db->top; i++) {
        printf("%s %d\n", db->records[i].name, db->records[i].age);
    }
}

int main() {
    database_t db;
    char name[MAX_RECORD_SIZE];
    int age;

    srand(time(NULL));

    init_database(&db);

    while (1) {
        printf("Add record (name/age): ");
        fgets(name, MAX_RECORD_SIZE, stdin);
        age = atoi(name);
        add_record(&db, name, age);
        print_database(&db);
    }

    return 0;
}