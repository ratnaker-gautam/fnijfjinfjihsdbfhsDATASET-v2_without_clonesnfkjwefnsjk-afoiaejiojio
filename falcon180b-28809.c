//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    float salary;
} Person;

typedef struct {
    Person data[MAX_ROWS][MAX_COLS];
    int numRows;
    int numCols;
} Database;

void createDatabase(Database* db) {
    db->numRows = 0;
    db->numCols = 0;
}

void addRow(Database* db) {
    db->numRows++;
}

void addCol(Database* db) {
    db->numCols++;
}

void addPerson(Database* db, int row, int col, const char* name, int age, float salary) {
    strncpy(db->data[row][col].name, name, MAX_NAME_LEN);
    db->data[row][col].age = age;
    db->data[row][col].salary = salary;
}

void printPerson(const Person* person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Salary: $%.2f\n", person->salary);
}

void printDatabase(const Database* db) {
    for (int i = 0; i < db->numRows; i++) {
        for (int j = 0; j < db->numCols; j++) {
            printPerson(&db->data[i][j]);
        }
    }
}

int main() {
    Database db;
    createDatabase(&db);

    addRow(&db);
    addCol(&db);

    addPerson(&db, 0, 0, "John Doe", 30, 50000);
    addPerson(&db, 0, 1, "Jane Smith", 28, 60000);

    printDatabase(&db);

    return 0;
}