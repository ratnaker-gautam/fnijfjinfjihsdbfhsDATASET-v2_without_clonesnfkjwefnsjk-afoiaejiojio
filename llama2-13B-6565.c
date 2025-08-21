//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 100
#define RECORD_SIZE 50

typedef struct record {
    char name[30];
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
        db->records[i].age = (int) (time(NULL) % 100) + 1;
        db->records[i].salary = (float) (time(NULL) % 1000) / 10.0;
    }
    db->capacity = DATABASE_SIZE;
}

void insert_record(database_t *db, char *name, int age, float salary) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            db->records[i].age = age;
            db->records[i].salary = salary;
            return;
        }
    }
    printf("Record not found. Adding new record...\n");
    strcpy(db->records[i].name, name);
    db->records[i].age = age;
    db->records[i].salary = salary;
    db->capacity++;
}

void print_database(database_t *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        printf("%d. %s (%d years old, %f salary)\n", i + 1, db->records[i].name, db->records[i].age, db->records[i].salary);
    }
}

int main() {
    database_t db;
    char name[30];
    int age, salary;

    init_database(&db);

    printf("Welcome to the database simulation! Please enter a name, age, and salary to add a record:\n");

    while (1) {
        printf("Enter a name: ");
        fgets(name, 30, stdin);
        printf("Enter an age: ");
        scanf("%d", &age);
        printf("Enter a salary: ");
        scanf("%f", &salary);

        insert_record(&db, name, age, salary);
        print_database(&db);

        printf("Do you want to add another record? (y/n): ");
        char choice = getchar();

        if (choice == 'n') {
            break;
        }
    }

    return 0;
}