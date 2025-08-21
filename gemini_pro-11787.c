//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 10

typedef struct {
    char name[32];
    int age;
    char gender;
} Person;

typedef struct {
    Person people[MAX_ROWS];
    int num_rows;
    int num_cols;
} Database;

void create_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 3;
}

void add_person(Database *db, Person person) {
    if (db->num_rows == MAX_ROWS) {
        printf("Error: Database is full.\n");
        return;
    }

    db->people[db->num_rows] = person;
    db->num_rows++;
}

void print_database(Database *db) {
    for (int i = 0; i < db->num_rows; i++) {
        printf("%s, %d, %c\n", db->people[i].name, db->people[i].age, db->people[i].gender);
    }
}

int main() {
    Database db;

    create_database(&db);

    Person person1 = {"Alice", 25, 'F'};
    add_person(&db, person1);

    Person person2 = {"Bob", 30, 'M'};
    add_person(&db, person2);

    print_database(&db);

    return 0;
}