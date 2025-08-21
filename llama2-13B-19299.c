//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 50
#define MAX_AGE 100
#define MAX_SALARY 100000

struct employee {
    char name[MAX_NAME_LENGTH];
    int age;
    double salary;
};

int main() {
    struct employee employee1, employee2, employee3;
    char name[MAX_NAME_LENGTH];
    int age;
    double salary;

    // Initialize employee1 with a valid name and age
    strcpy(employee1.name, "John Doe");
    employee1.age = 35;
    employee1.salary = 50000.0;

    // Initialize employee2 with an invalid name
    strcpy(employee2.name, " ");
    employee2.age = 25;
    employee2.salary = 25000.0;

    // Initialize employee3 with a missing name
    employee3.age = 40;
    employee3.salary = 75000.0;

    // Print the employees' information
    printf("Employee 1:\n");
    printf("Name: %s\n", employee1.name);
    printf("Age: %d\n", employee1.age);
    printf("Salary: %f\n", employee1.salary);

    printf("Employee 2:\n");
    printf("Name: %s\n", employee2.name);
    printf("Age: %d\n", employee2.age);
    printf("Salary: %f\n", employee2.salary);

    printf("Employee 3:\n");
    printf("Age: %d\n", employee3.age);
    printf("Salary: %f\n", employee3.salary);

    // Handle errors for each employee
    if (employee1.name[0] == ' ') {
        printf("Error: invalid name for employee 1\n");
    }

    if (employee2.name[0] == '\0') {
        printf("Error: missing name for employee 2\n");
    }

    if (employee3.age < 0 || employee3.age > MAX_AGE) {
        printf("Error: invalid age for employee 3\n");
    }

    if (employee3.salary < 0 || employee3.salary > MAX_SALARY) {
        printf("Error: invalid salary for employee 3\n");
    }

    return 0;
}