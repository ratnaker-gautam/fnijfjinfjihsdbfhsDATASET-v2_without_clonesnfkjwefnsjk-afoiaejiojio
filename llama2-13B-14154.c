//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the structure to hold the data
typedef struct {
    char name[50];
    int age;
    float salary;
} employee;

// Define the database
employee employees[5] = {
    {"Alice", 25, 50000.00},
    {"Bob", 30, 70000.00},
    {"Charlie", 35, 90000.00},
    {"David", 20, 30000.00},
    {"Eve", 40, 60000.00}
};

// Function to insert an employee into the database
void insert_employee(employee *new_employee) {
    int i;
    for (i = 0; i < 5; i++) {
        if (strcmp(employees[i].name, new_employee->name) > 0) {
            break;
        }
    }
    if (i == 5) {
        printf("Sorry, the database is full! :O\n");
        return;
    }
    strcpy(employees[i].name, new_employee->name);
    employees[i].age = new_employee->age;
    employees[i].salary = new_employee->salary;
    printf("New employee added! :D\n");
}

// Function to search for an employee in the database
void search_employee(char *name) {
    int i;
    for (i = 0; i < 5; i++) {
        if (strcmp(employees[i].name, name) == 0) {
            printf("Found! %s is %d years old and earns %f\n", name, employees[i].age, employees[i].salary);
            return;
        }
    }
    printf("Not found :(");
}

int main() {
    // Insert some employees
    employee new_employee1 = {"Alice", 25, 50000.00};
    employee new_employee2 = {"Bob", 30, 70000.00};
    employee new_employee3 = {"Charlie", 35, 90000.00};
    insert_employee(&new_employee1);
    insert_employee(&new_employee2);
    insert_employee(&new_employee3);

    // Search for an employee
    search_employee("Alice");

    return 0;
}