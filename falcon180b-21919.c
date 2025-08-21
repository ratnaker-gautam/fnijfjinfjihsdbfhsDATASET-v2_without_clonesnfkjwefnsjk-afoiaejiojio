//Falcon-180B DATASET v1.0 Category: Database querying ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
    float salary;
} Employee;

void print_employees(Employee* employees, int num_employees) {
    printf("Name\tID\tSalary\n");
    for (int i = 0; i < num_employees; i++) {
        printf("%s\t%d\t%.2f\n", employees[i].name, employees[i].id, employees[i].salary);
    }
}

int main() {
    Employee employees[MAX_ROWS];
    int num_employees = 0;

    // Read employee data from a CSV file
    FILE* fp = fopen("employees.csv", "r");
    if (fp == NULL) {
        printf("Error: Unable to open employees.csv\n");
        return 1;
    }

    char line[MAX_NAME_LEN + 100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }
        strcpy(employees[num_employees].name, token);
        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }
        employees[num_employees].id = atoi(token);
        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }
        employees[num_employees].salary = atof(token);
        num_employees++;
    }
    fclose(fp);

    // Sort employees by salary in descending order
    for (int i = 0; i < num_employees - 1; i++) {
        for (int j = i + 1; j < num_employees; j++) {
            if (employees[j].salary > employees[i].salary) {
                Employee temp = employees[i];
                employees[i] = employees[j];
                employees[j] = temp;
            }
        }
    }

    // Print top 10 highest paid employees
    printf("Top 10 highest paid employees:\n");
    print_employees(employees, 10);

    return 0;
}