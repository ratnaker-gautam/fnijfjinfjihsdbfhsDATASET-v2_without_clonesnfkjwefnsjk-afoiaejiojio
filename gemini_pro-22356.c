//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 10
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    float salary;
} Employee;

typedef struct {
    Employee employees[MAX_ROWS];
    int num_rows;
} Database;

Database db;

void create_database() {
    db.num_rows = 0;
}

void insert_employee(Employee emp) {
    if (db.num_rows >= MAX_ROWS) {
        printf("Error: Database is full.\n");
        return;
    }

    db.employees[db.num_rows++] = emp;
}

void print_database() {
    for (int i = 0; i < db.num_rows; i++) {
        printf("%s, %d, %.2f\n", db.employees[i].name, db.employees[i].age, db.employees[i].salary);
    }
}

int main() {
    create_database();

    Employee emp1 = {"John Doe", 30, 50000.00};
    insert_employee(emp1);

    Employee emp2 = {"Jane Doe", 25, 40000.00};
    insert_employee(emp2);

    print_database();

    return 0;
}