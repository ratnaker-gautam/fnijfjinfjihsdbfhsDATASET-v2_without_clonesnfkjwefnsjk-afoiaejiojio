//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 10

typedef struct {
    char name[30];
    int age;
    float salary;
} Employee;

Employee employees[MAX_ROWS];
int num_employees = 0;

void add_employee(Employee *employee) {
    if (num_employees >= MAX_ROWS) {
        printf("Database is full. Cannot add more employees.\n");
        return;
    }

    employees[num_employees++] = *employee;
}

void print_employees() {
    for (int i = 0; i < num_employees; i++) {
        printf("%s, %d, %.2f\n", employees[i].name, employees[i].age, employees[i].salary);
    }
}

void find_employee_by_name(char *name) {
    for (int i = 0; i < num_employees; i++) {
        if (strcmp(employees[i].name, name) == 0) {
            printf("%s, %d, %.2f\n", employees[i].name, employees[i].age, employees[i].salary);
            return;
        }
    }

    printf("Employee not found.\n");
}

void find_employee_by_age(int age) {
    for (int i = 0; i < num_employees; i++) {
        if (employees[i].age == age) {
            printf("%s, %d, %.2f\n", employees[i].name, employees[i].age, employees[i].salary);
            return;
        }
    }

    printf("Employee not found.\n");
}

void find_employee_by_salary(float salary) {
    for (int i = 0; i < num_employees; i++) {
        if (employees[i].salary == salary) {
            printf("%s, %d, %.2f\n", employees[i].name, employees[i].age, employees[i].salary);
            return;
        }
    }

    printf("Employee not found.\n");
}

int main() {
    Employee employee1 = {"John Doe", 30, 50000.00};
    Employee employee2 = {"Jane Doe", 25, 40000.00};
    Employee employee3 = {"John Smith", 40, 60000.00};

    add_employee(&employee1);
    add_employee(&employee2);
    add_employee(&employee3);

    print_employees();

    find_employee_by_name("John Doe");
    find_employee_by_age(30);
    find_employee_by_salary(50000.00);

    return 0;
}