//Falcon-180B DATASET v1.0 Category: Database querying ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int age;
} Person;

void create_table(FILE *db) {
    fprintf(db, "CREATE TABLE IF NOT EXISTS people (name TEXT, age INTEGER);\n");
}

void insert_person(FILE *db, const char *name, int age) {
    fprintf(db, "INSERT INTO people (name, age) VALUES ('%s', %d);\n", name, age);
}

void update_person(FILE *db, const char *name, int age) {
    fprintf(db, "UPDATE people SET age = %d WHERE name = '%s';\n", age, name);
}

void delete_person(FILE *db, const char *name) {
    fprintf(db, "DELETE FROM people WHERE name = '%s';\n", name);
}

void select_all_people(FILE *db) {
    fprintf(db, "SELECT * FROM people;\n");
}

int main() {
    FILE *db = fopen("database.sql", "w");

    if (!db) {
        printf("Error: Could not create database file.\n");
        return 1;
    }

    create_table(db);

    Person p1 = {"John", 30};
    Person p2 = {"Jane", 25};

    insert_person(db, p1.name, p1.age);
    insert_person(db, p2.name, p2.age);

    update_person(db, p1.name, 31);

    delete_person(db, p2.name);

    select_all_people(db);

    fclose(db);

    return 0;
}