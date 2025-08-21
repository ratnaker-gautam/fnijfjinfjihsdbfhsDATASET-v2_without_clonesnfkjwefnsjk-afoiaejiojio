//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 100
#define MAX_AGE 120
#define MAX_SALARY 1000000
#define MAX_NUM_EMPLOYEES 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float salary;
} Employee;

void addEmployee(Employee* employees, int* numEmployees, char* name, int age, float salary) {
    if (*numEmployees >= MAX_NUM_EMPLOYEES) {
        printf("Maximum number of employees reached\n");
        return;
    }
    strcpy(employees[*numEmployees].name, name);
    employees[*numEmployees].age = age;
    employees[*numEmployees].salary = salary;
    (*numEmployees)++;
}

void printEmployees(Employee* employees, int numEmployees) {
    for (int i = 0; i < numEmployees; i++) {
        printf("Employee %d: %s, %d, %.2f\n", i, employees[i].name, employees[i].age, employees[i].salary);
    }
}

void removeEmployee(Employee* employees, int* numEmployees, int index) {
    if (index < 0 || index >= *numEmployees) {
        printf("Invalid index\n");
        return;
    }
    for (int i = index; i < *numEmployees - 1; i++) {
        employees[i] = employees[i + 1];
    }
    (*numEmployees)--;
}

void updateEmployee(Employee* employees, int* numEmployees, int index, char* name, int age, float salary) {
    if (index < 0 || index >= *numEmployees) {
        printf("Invalid index\n");
        return;
    }
    strcpy(employees[index].name, name);
    employees[index].age = age;
    employees[index].salary = salary;
}

int main() {
    srand(time(NULL));
    Employee employees[MAX_NUM_EMPLOYEES];
    int numEmployees = 0;

    // Add employees
    addEmployee(employees, &numEmployees, "John", 25, 50000.00);
    addEmployee(employees, &numEmployees, "Jane", 30, 60000.00);
    addEmployee(employees, &numEmployees, "Bob", 40, 70000.00);

    // Print employees
    printEmployees(employees, numEmployees);

    // Remove employee
    removeEmployee(employees, &numEmployees, 1);

    // Update employee
    updateEmployee(employees, &numEmployees, 0, "John Doe", 25, 55000.00);

    // Print employees again
    printEmployees(employees, numEmployees);

    return 0;
}