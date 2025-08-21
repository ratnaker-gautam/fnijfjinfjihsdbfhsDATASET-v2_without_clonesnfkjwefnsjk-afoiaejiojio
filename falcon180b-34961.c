//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000

typedef struct {
    char name[50];
    int age;
    float salary;
} Employee;

void addEmployee(Employee* employees, int numEmployees, char* name, int age, float salary) {
    if (numEmployees >= MAX_ENTRIES) {
        printf("Error: Cannot add more employees. Database is full.\n");
        return;
    }

    strcpy(employees[numEmployees].name, name);
    employees[numEmployees].age = age;
    employees[numEmployees].salary = salary;
    numEmployees++;
}

void viewEmployees(Employee* employees, int numEmployees) {
    printf("Employee Database:\n");
    printf("--------------------\n");
    printf("Name\tAge\tSalary\n");

    for (int i = 0; i < numEmployees; i++) {
        printf("%s\t%d\t%.2f\n", employees[i].name, employees[i].age, employees[i].salary);
    }
}

void searchEmployee(Employee* employees, int numEmployees, char* name) {
    int index = -1;

    for (int i = 0; i < numEmployees; i++) {
        if (strcmp(employees[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Employee not found.\n");
    } else {
        printf("Employee found:\n");
        printf("Name: %s\n", employees[index].name);
        printf("Age: %d\n", employees[index].age);
        printf("Salary: %.2f\n", employees[index].salary);
    }
}

int main() {
    Employee employees[MAX_ENTRIES];
    int numEmployees = 0;

    addEmployee(employees, numEmployees, "John Doe", 25, 50000.00);
    addEmployee(employees, numEmployees, "Jane Smith", 30, 60000.00);
    addEmployee(employees, numEmployees, "Alice Johnson", 35, 70000.00);

    printf("Database after adding employees:\n");
    viewEmployees(employees, numEmployees);

    searchEmployee(employees, numEmployees, "John Doe");
    searchEmployee(employees, numEmployees, "Bob Smith");

    return 0;
}