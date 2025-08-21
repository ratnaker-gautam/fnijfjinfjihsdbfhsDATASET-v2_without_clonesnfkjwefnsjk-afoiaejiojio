//LLAMA2-13B DATASET v1.0 Category: Database querying ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LEN 50
#define MAX_AGE 100
#define MAX_SALARY 100000

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    double salary;
} employee_t;

employee_t employees[] = {
    {"Alice", 25, 50000},
    {"Bob", 30, 80000},
    {"Charlie", 35, 100000},
    {"David", 20, 30000},
    {"Eve", 40, 60000}
};

int main() {
    int i, j, k;
    char search_string[50];
    double avg_salary;

    // Print the employee list
    for (i = 0; i < sizeof(employees) / sizeof(employees[0]); i++) {
        printf("%d. %s (%d years old, salary: %f)\n", i + 1, employees[i].name, employees[i].age, employees[i].salary);
    }

    // Ask the user to input a search criteria
    printf("Enter a search criteria (name, age, or salary): ");
    fgets(search_string, 50, stdin);

    // Search the employee list based on the input criteria
    for (i = 0; i < sizeof(employees) / sizeof(employees[0]); i++) {
        if (strcmp(search_string, employees[i].name) == 0) {
            printf("%d. %s (%d years old, salary: %f)\n", i + 1, employees[i].name, employees[i].age, employees[i].salary);
        } else if (atol(search_string) == employees[i].age) {
            printf("%d. %s (%d years old, salary: %f)\n", i + 1, employees[i].name, employees[i].age, employees[i].salary);
        } else if (fabs(employees[i].salary - atof(search_string)) < 1) {
            printf("%d. %s (%d years old, salary: %f)\n", i + 1, employees[i].name, employees[i].age, employees[i].salary);
        }
    }

    // Calculate the average salary
    avg_salary = 0;
    for (i = 0; i < sizeof(employees) / sizeof(employees[0]); i++) {
        avg_salary += employees[i].salary;
    }
    avg_salary /= sizeof(employees) / sizeof(employees[0]);
    printf("Average salary: %f\n", avg_salary);

    return 0;
}