//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: genius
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
        db->records[i].name[0] = '\0';
        db->records[i].age = (int)time(NULL);
        db->records[i].salary = (float)rand() / RAND_MAX;
    }
    db->capacity = DATABASE_SIZE;
}

int search_record(database_t *db, char *name) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_record(database_t *db, char *name, int age, float salary) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (db->records[i].name[0] == '\0') {
            break;
        }
    }
    if (i == DATABASE_SIZE) {
        printf("Database is full, cannot add more records.\n");
        return;
    }
    strcpy(db->records[i].name, name);
    db->records[i].age = age;
    db->records[i].salary = salary;
    db->capacity++;
}

void print_record(database_t *db, int index) {
    printf("Record %d: Name: %s, Age: %d, Salary: %f\n", index, db->records[index].name, db->records[index].age, db->records[index].salary);
}

int main() {
    database_t db;
    char name[20];
    int age, salary;

    init_database(&db);

    printf("Welcome to the database simulation!\n");

    while (1) {
        printf("Please enter a command: ");
        scanf(" %s", name);

        if (strcmp(name, "add") == 0) {
            scanf("%d %d %f", &age, &salary);
            add_record(&db, name, age, salary);
        } else if (strcmp(name, "search") == 0) {
            scanf("%s", name);
            int index = search_record(&db, name);
            if (index != -1) {
                print_record(&db, index);
            } else {
                printf("Record not found.\n");
            }
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}