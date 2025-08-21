//Falcon-180B DATASET v1.0 Category: Database querying ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_LENGTH 1000

typedef struct {
    char name[MAX_LENGTH];
    int age;
    char gender[MAX_LENGTH];
} Person;

typedef struct {
    Person data[MAX_ROWS];
    int num_rows;
    int num_cols;
} Database;

void create_database(Database* db) {
    db->num_rows = 0;
    db->num_cols = 3;
}

void add_person(Database* db, Person person) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: Database is full.\n");
        return;
    }

    strcpy(db->data[db->num_rows].name, person.name);
    db->data[db->num_rows].age = person.age;
    strcpy(db->data[db->num_rows].gender, person.gender);

    db->num_rows++;
}

void delete_person(Database* db, int row) {
    if (row < 0 || row >= db->num_rows) {
        printf("Error: Invalid row number.\n");
        return;
    }

    db->num_rows--;

    for (int i = row; i < db->num_rows; i++) {
        strcpy(db->data[i].name, db->data[i+1].name);
        db->data[i].age = db->data[i+1].age;
        strcpy(db->data[i].gender, db->data[i+1].gender);
    }
}

void print_database(Database* db) {
    printf("Name\tAge\tGender\n");

    for (int i = 0; i < db->num_rows; i++) {
        printf("%s\t%d\t%s\n", db->data[i].name, db->data[i].age, db->data[i].gender);
    }
}

int main() {
    Database db;
    create_database(&db);

    add_person(&db, (Person) {"John", 25, "Male"});
    add_person(&db, (Person) {"Jane", 30, "Female"});
    add_person(&db, (Person) {"Bob", 40, "Male"});

    print_database(&db);

    delete_person(&db, 1);

    print_database(&db);

    return 0;
}