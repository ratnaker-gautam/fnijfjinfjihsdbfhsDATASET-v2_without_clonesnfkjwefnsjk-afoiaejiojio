//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[100];
    int age;
    float salary;
    char address[100];
} Employee;

Employee* createEmployee(char name[], int age, float salary, char address[]) {
    Employee* employee = (Employee*)malloc(sizeof(Employee));
    if (employee == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    strcpy(employee->name, name);
    employee->age = age;
    employee->salary = salary;
    strcpy(employee->address, address);
    return employee;
}

void displayEmployee(Employee* employee) {
    printf("Name: %s\n", employee->name);
    printf("Age: %d\n", employee->age);
    printf("Salary: %f\n", employee->salary);
    printf("Address: %s\n", employee->address);
}

int main() {
    char name[100];
    int age;
    float salary;
    char address[100];

    printf("Enter employee details: ");
    fgets(name, sizeof(name), stdin);
    fgets(address, sizeof(address), stdin);

    age = atoi(name);
    salary = atof(address);

    Employee* employee = createEmployee(name, age, salary, address);
    displayEmployee(employee);

    free(employee);
    return 0;
}