//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[20];
    int age;
    double salary;
} Employee;

int main() {
    Employee employees[100];
    int numEmployees = 0;
    char line[100];

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char *token;
        char *token2;
        int i = 0;
        int j = 0;

        token = strtok(line, " ");
        numEmployees++;

        while (token!= NULL) {
            if (i == 0) {
                employees[j].id = atoi(token);
            } else if (i == 1) {
                strncpy(employees[j].name, token, sizeof(employees[j].name));
            } else if (i == 2) {
                employees[j].age = atoi(token);
            } else if (i == 3) {
                employees[j].salary = atof(token);
            }

            token2 = strtok(NULL, " ");
            i++;
            j++;
        }
    }

    printf("Number of employees: %d\n", numEmployees);

    for (int i = 0; i < numEmployees; i++) {
        printf("Employee ID: %d\n", employees[i].id);
        printf("Name: %s\n", employees[i].name);
        printf("Age: %d\n", employees[i].age);
        printf("Salary: %.2f\n", employees[i].salary);
    }

    return 0;
}