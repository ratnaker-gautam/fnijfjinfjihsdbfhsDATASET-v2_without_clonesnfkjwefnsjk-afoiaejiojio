//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: Ada Lovelace
// Ada Lovelace's Analytical Engine Code

// Import necessary libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define data types
typedef struct {
    int age;
    char *name;
    float salary;
} Employee;

// Define function prototypes
void printEmployee(Employee employee);
Employee *createEmployee(int age, char *name, float salary);
void sortEmployees(Employee *employees, int numEmployees);

// Main function
int main() {
    // Create an array of employees
    Employee employees[] = {
        {25, "John Doe", 1000.0},
        {30, "Jane Doe", 1500.0},
        {35, "Peter Jones", 2000.0}
    };

    // Get the number of employees
    int numEmployees = sizeof(employees) / sizeof(employees[0]);

    // Sort the employees by age
    sortEmployees(employees, numEmployees);

    // Print the employees
    for (int i = 0; i < numEmployees; i++) {
        printEmployee(employees[i]);
    }

    return 0;
}

// Function to print an employee
void printEmployee(Employee employee) {
    printf("Name: %s\n", employee.name);
    printf("Age: %d\n", employee.age);
    printf("Salary: %.2f\n\n", employee.salary);
}

// Function to create an employee
Employee *createEmployee(int age, char *name, float salary) {
    // Allocate memory for the employee
    Employee *employee = (Employee *)malloc(sizeof(Employee));

    // Set the employee's age, name, and salary
    employee->age = age;
    employee->name = strdup(name);
    employee->salary = salary;

    // Return the employee
    return employee;
}

// Function to sort employees by age
void sortEmployees(Employee *employees, int numEmployees) {
    for (int i = 0; i < numEmployees - 1; i++) {
        for (int j = i + 1; j < numEmployees; j++) {
            if (employees[i].age > employees[j].age) {
                // Swap the two employees
                Employee temp = employees[i];
                employees[i] = employees[j];
                employees[j] = temp;
            }
        }
    }
}