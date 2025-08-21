//Falcon-180B DATASET v1.0 Category: Memory management ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *name;
    int age;
    float salary;
} Employee;

int main() {
    int num_employees = 0;
    Employee *employees = NULL;

    // Dynamically allocate memory for employee array
    employees = (Employee*) malloc(sizeof(Employee) * MAX_SIZE);

    // Check if memory allocation was successful
    if (employees == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }

    // Initialize employee array
    for (int i = 0; i < MAX_SIZE; i++) {
        employees[i].name = NULL;
        employees[i].age = 0;
        employees[i].salary = 0.0;
    }

    while (1) {
        printf("\nEnter 1 to add an employee, 2 to display employee details or 0 to exit:\n");
        int choice;
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            char name[50];
            int age;
            float salary;

            printf("Enter employee name:\n");
            scanf("%s", name);

            printf("Enter employee age:\n");
            scanf("%d", &age);

            printf("Enter employee salary:\n");
            scanf("%f", &salary);

            if (num_employees == MAX_SIZE) {
                printf("Error: Maximum number of employees reached.\n");
            } else {
                employees[num_employees].name = strdup(name);
                employees[num_employees].age = age;
                employees[num_employees].salary = salary;
                num_employees++;
            }
        } else if (choice == 2) {
            int index;

            printf("Enter employee index:\n");
            scanf("%d", &index);

            if (index >= 0 && index < num_employees) {
                printf("Employee name: %s\n", employees[index].name);
                printf("Employee age: %d\n", employees[index].age);
                printf("Employee salary: %.2f\n", employees[index].salary);
            } else {
                printf("Error: Invalid employee index.\n");
            }
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    free(employees);
    return 0;
}