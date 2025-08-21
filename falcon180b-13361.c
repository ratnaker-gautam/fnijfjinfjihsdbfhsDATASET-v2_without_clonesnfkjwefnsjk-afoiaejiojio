//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_AGE 120

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

void createTable(FILE *file) {
    fprintf(file, "CREATE TABLE IF NOT EXISTS people (");
    fprintf(file, "name TEXT,");
    fprintf(file, "age INTEGER);");
}

void insertPerson(FILE *file, const char *name, int age) {
    fprintf(file, "INSERT INTO people (name, age) VALUES ('%s', %d);", name, age);
}

void updatePersonAge(FILE *file, const char *name, int age) {
    fprintf(file, "UPDATE people SET age = %d WHERE name = '%s';", age, name);
}

void deletePerson(FILE *file, const char *name) {
    fprintf(file, "DELETE FROM people WHERE name = '%s';", name);
}

void selectAll(FILE *file) {
    fprintf(file, "SELECT * FROM people;");
}

int main() {
    FILE *dbFile = fopen("database.sql", "w");

    if (dbFile == NULL) {
        printf("Error: Could not create database file.\n");
        return 1;
    }

    createTable(dbFile);
    insertPerson(dbFile, "Alice", 25);
    insertPerson(dbFile, "Bob", 30);
    insertPerson(dbFile, "Charlie", 35);

    fclose(dbFile);

    dbFile = fopen("database.sql", "r");

    if (dbFile == NULL) {
        printf("Error: Could not open database file.\n");
        return 1;
    }

    selectAll(dbFile);
    updatePersonAge(dbFile, "Alice", 26);
    deletePerson(dbFile, "Charlie");

    fclose(dbFile);

    return 0;
}