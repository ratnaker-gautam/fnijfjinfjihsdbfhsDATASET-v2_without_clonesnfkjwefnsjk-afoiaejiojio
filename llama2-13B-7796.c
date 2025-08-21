//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define database structure
typedef struct {
    char name[50];
    int age;
    float salary;
} employee;

// Define array to store database
employee employees[10];

// Function to add employee to database
void add_employee(employee *e) {
    int i = 0;
    for (i = 0; i < 10; i++) {
        if (strcmp(employees[i].name, e->name) == 0) {
            break;
        }
    }
    if (i == 10) {
        printf("Database is full, cannot add more employees\n");
        return;
    }
    employees[i] = *e;
}

// Function to retrieve all employees
void print_all_employees() {
    int i = 0;
    for (i = 0; i < 10; i++) {
        printf("%d. %s (%d years old, %f salary)\n", i + 1, employees[i].name, employees[i].age, employees[i].salary);
    }
}

// Function to retrieve an employee by name
void print_employee_by_name(char *name) {
    int i = 0;
    for (i = 0; i < 10; i++) {
        if (strcmp(employees[i].name, name) == 0) {
            printf("%d. %s (%d years old, %f salary)\n", i + 1, employees[i].name, employees[i].age, employees[i].salary);
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    // Add some employees to the database
    employee e1 = {"Alice", 25, 50000.0};
    employee e2 = {"Bob", 30, 80000.0};
    employee e3 = {"Charlie", 20, 40000.0};
    employee e4 = {"David", 35, 60000.0};
    employee e5 = {"Eve", 28, 70000.0};

    add_employee(&e1);
    add_employee(&e2);
    add_employee(&e3);
    add_employee(&e4);
    add_employee(&e5);

    // Print all employees
    print_all_employees();

    // Print an employee by name
    print_employee_by_name("Alice");

    return 0;
}