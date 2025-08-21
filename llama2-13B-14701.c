//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DB_SIZE 100
#define RECORD_SIZE 50

typedef struct {
    char name[RECORD_SIZE];
    int age;
} record_t;

typedef struct {
    record_t records[DB_SIZE];
    int top;
} database_t;

void init_database(database_t* db) {
    int i;
    for (i = 0; i < DB_SIZE; i++) {
        strcpy(db->records[i].name, "Person ");
        db->records[i].age = i % 10;
    }
    db->top = 0;
}

void insert_record(database_t* db, char* name, int age) {
    int i;
    for (i = 0; i < db->top; i++) {
        if (strcmp(db->records[i].name, name) > 0) {
            break;
        }
    }
    if (i == db->top) {
        printf("Record already exists.\n");
        return;
    }
    strcpy(db->records[i].name, name);
    db->records[i].age = age;
    db->top++;
}

void print_database(database_t* db) {
    int i;
    for (i = 0; i < db->top; i++) {
        printf("%d. %s (%d)\n", i, db->records[i].name, db->records[i].age);
    }
}

int search_record(database_t* db, char* name) {
    int i;
    for (i = 0; i < db->top; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    database_t db;
    init_database(&db);

    char name[RECORD_SIZE];
    int age;
    while (1) {
        printf("Enter name: ");
        fgets(name, RECORD_SIZE, stdin);
        age = rand() % 100;
        insert_record(&db, name, age);

        printf("Database size: %d\n", db.top);

        if (search_record(&db, name) != -1) {
            printf("Found record %d\n", search_record(&db, name));
        } else {
            printf("Record not found\n");
        }
    }

    return 0;
}