//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

typedef struct {
    char *name;
    int age;
    double salary;
} Employee;

Employee *create_employee(char *name, int age, double salary) {
    Employee *employee = (Employee *) malloc(sizeof(Employee));
    employee->name = (char *) malloc(strlen(name) + 1);
    strcpy(employee->name, name);
    employee->age = age;
    employee->salary = salary;
    return employee;
}

void print_employee(Employee *employee) {
    printf("Employee:\n");
    printf("\tName: %s\n", employee->name);
    printf("\tAge: %d\n", employee->age);
    printf("\tSalary: %f\n", employee->salary);
}

int main() {
    Employee *employees[10];
    employees[0] = create_employee("John Smith", 30, 50000.0);
    employees[1] = create_employee("Jane Doe", 25, 40000.0);
    employees[2] = create_employee("John Doe", 35, 60000.0);
    employees[3] = create_employee("Jane Smith", 28, 55000.0);
    employees[4] = create_employee("John Doe", 32, 70000.0);
    employees[5] = create_employee("Jane Smith", 30, 65000.0);
    employees[6] = create_employee("John Doe", 34, 80000.0);
    employees[7] = create_employee("Jane Smith", 29, 75000.0);
    employees[8] = create_employee("John Doe", 33, 90000.0);
    employees[9] = create_employee("Jane Smith", 27, 85000.0);

    for (int i = 0; i < 10; i++) {
        print_employee(employees[i]);
    }

    for (int i = 0; i < 10; i++) {
        free(employees[i]);
    }

    return 0;
}