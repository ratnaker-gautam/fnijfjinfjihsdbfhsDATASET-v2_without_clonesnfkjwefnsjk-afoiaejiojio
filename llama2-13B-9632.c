//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 100
#define RECORD_SIZE 50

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
        db->records[i].name[0] = '\0';
        db->records[i].age = 0;
    }
    db->capacity = 0;
}

void add_record(database_t *db, char *name, int age) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        if (strcmp(db->records[i].name, name) > 0) {
            break;
        }
    }
    if (i == db->capacity) {
        printf("Database full, cannot add more records\n");
        return;
    }
    strcpy(db->records[i].name, name);
    db->records[i].age = age;
    db->capacity++;
}

void print_database(database_t *db) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        printf("%s %d\n", db->records[i].name, db->records[i].age);
    }
}

int main() {
    srand(time(NULL));
    database_t db;
    init_database(&db);

    char name[RECORD_SIZE];
    int age;
    for (int i = 0; i < 10; i++) {
        printf("Add record (press enter to exit): ");
        fgets(name, RECORD_SIZE, stdin);
        age = rand() % 100;
        add_record(&db, name, age);
    }

    print_database(&db);

    return 0;
}