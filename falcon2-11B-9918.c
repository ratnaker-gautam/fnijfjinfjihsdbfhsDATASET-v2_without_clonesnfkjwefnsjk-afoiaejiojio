//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 100
#define MAX_DEPARTMENTS 50

typedef struct employee {
    int id;
    char name[50];
    float salary;
} Employee;

typedef struct department {
    int id;
    char name[50];
} Department;

int main() {
    Employee employees[MAX_EMPLOYEES];
    Department departments[MAX_DEPARTMENTS];
    int num_employees = 0;
    int num_departments = 0;

    printf("Create database\n");
    for (int i = 0; i < MAX_EMPLOYEES; i++) {
        employees[i].id = i;
        strcpy(employees[i].name, "");
        employees[i].salary = 0.0;
    }
    for (int i = 0; i < MAX_DEPARTMENTS; i++) {
        departments[i].id = i;
        strcpy(departments[i].name, "");
    }

    printf("Employees:\n");
    for (int i = 0; i < MAX_EMPLOYEES; i++) {
        printf("%d %s %.2f\n", employees[i].id, employees[i].name, employees[i].salary);
    }
    printf("Departments:\n");
    for (int i = 0; i < MAX_DEPARTMENTS; i++) {
        printf("%d %s\n", departments[i].id, departments[i].name);
    }

    printf("Add employee\n");
    Employee new_employee;
    strcpy(new_employee.name, "John Doe");
    new_employee.salary = 50000.0;
    employees[num_employees].id = num_employees + 1;
    strcpy(employees[num_employees].name, new_employee.name);
    employees[num_employees].salary = new_employee.salary;
    num_employees++;
    printf("%d %s %.2f\n", employees[num_employees - 1].id, employees[num_employees - 1].name, employees[num_employees - 1].salary);

    printf("Delete employee\n");
    for (int i = 0; i < MAX_EMPLOYEES; i++) {
        if (strcmp(employees[i].name, "John Doe") == 0) {
            for (int j = i; j < num_employees - 1; j++) {
                employees[j].id = employees[j + 1].id;
                strcpy(employees[j].name, employees[j + 1].name);
                employees[j].salary = employees[j + 1].salary;
            }
            num_employees--;
            break;
        }
    }
    printf("Employees:\n");
    for (int i = 0; i < MAX_EMPLOYEES; i++) {
        printf("%d %s %.2f\n", employees[i].id, employees[i].name, employees[i].salary);
    }

    printf("Update employee\n");
    strcpy(new_employee.name, "Jane Doe");
    new_employee.salary = 60000.0;
    for (int i = 0; i < num_employees; i++) {
        if (strcmp(employees[i].name, "John Doe") == 0) {
            employees[i].id = num_employees + 1;
            strcpy(employees[i].name, new_employee.name);
            employees[i].salary = new_employee.salary;
            break;
        }
    }
    printf("%d %s %.2f\n", employees[num_employees - 1].id, employees[num_employees - 1].name, employees[num_employees - 1].salary);

    return 0;
}