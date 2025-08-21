//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100

typedef struct {
    char name[50];
    int age;
    float salary;
} employee;

typedef struct {
    char name[50];
    int num_employees;
    employee employees[TABLE_SIZE];
} department;

department departments[TABLE_SIZE];

void add_employee(char *department_name, char *employee_name, int age, float salary) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (strcmp(departments[i].name, department_name) == 0) {
            if (departments[i].num_employees < TABLE_SIZE) {
                strcpy(departments[i].employees[departments[i].num_employees].name, employee_name);
                departments[i].employees[departments[i].num_employees].age = age;
                departments[i].employees[departments[i].num_employees].salary = salary;
                departments[i].num_employees++;
            } else {
                printf("Error: Table is full.\n");
            }
            return;
        }
    }
    printf("Error: Department not found.\n");
}

void print_department(char *department_name) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (strcmp(departments[i].name, department_name) == 0) {
            printf("Department: %s\n", departments[i].name);
            printf("Number of employees: %d\n", departments[i].num_employees);
            for (int j = 0; j < departments[i].num_employees; j++) {
                printf("Employee %d:\n", j + 1);
                printf("Name: %s\n", departments[i].employees[j].name);
                printf("Age: %d\n", departments[i].employees[j].age);
                printf("Salary: %.2f\n", departments[i].employees[j].salary);
            }
            return;
        }
    }
    printf("Error: Department not found.\n");
}

int main() {
    // Initialize the database
    for (int i = 0; i < TABLE_SIZE; i++) {
        strcpy(departments[i].name, "");
        departments[i].num_employees = 0;
    }

    // Add some employees to the database
    add_employee("Sales", "John Doe", 30, 50000.00);
    add_employee("Sales", "Jane Doe", 25, 40000.00);
    add_employee("Marketing", "Bill Smith", 40, 60000.00);
    add_employee("Marketing", "Susan Smith", 35, 50000.00);
    add_employee("Engineering", "Tom Jones", 30, 70000.00);
    add_employee("Engineering", "Mary Jones", 25, 60000.00);

    // Print the database
    print_department("Sales");
    print_department("Marketing");
    print_department("Engineering");

    return 0;
}