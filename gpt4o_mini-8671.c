//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    int age;
    float salary;
} Employee;

void readData(Employee employees[], int *count) {
    FILE *file = fopen("employees.txt", "r");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (*count < MAX_RECORDS && fscanf(file, "%99s %d %f", employees[*count].name, &employees[*count].age, &employees[*count].salary) == 3) {
        (*count)++;
    }

    fclose(file);
}

void displayData(const Employee employees[], int count) {
    printf("\nEmployees Data:\n");
    printf("Name\tAge\tSalary\n");
    printf("------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%d\t%.2f\n", employees[i].name, employees[i].age, employees[i].salary);
    }
}

void findAverageSalary(const Employee employees[], int count) {
    float totalSalary = 0;
    for (int i = 0; i < count; i++) {
        totalSalary += employees[i].salary;
    }
    float averageSalary = totalSalary / count;
    printf("\nAverage Salary: %.2f\n", averageSalary);
}

void findHighestSalary(const Employee employees[], int count) {
    float highestSalary = employees[0].salary;
    char highestPaid[MAX_LENGTH];
    strcpy(highestPaid, employees[0].name);

    for (int i = 1; i < count; i++) {
        if (employees[i].salary > highestSalary) {
            highestSalary = employees[i].salary;
            strcpy(highestPaid, employees[i].name);
        }
    }
    printf("Highest Paid Employee: %s with Salary: %.2f\n", highestPaid, highestSalary);
}

void filterEmployeesByAge(const Employee employees[], int count, int ageThreshold) {
    printf("\nEmployees older than %d:\n", ageThreshold);
    printf("Name\tAge\tSalary\n");
    printf("------------------------\n");
    for (int i = 0; i < count; i++) {
        if (employees[i].age > ageThreshold) {
            printf("%s\t%d\t%.2f\n", employees[i].name, employees[i].age, employees[i].salary);
        }
    }
}

int main() {
    Employee employees[MAX_RECORDS];
    int count;

    readData(employees, &count);
    displayData(employees, count);
    
    findAverageSalary(employees, count);
    findHighestSalary(employees, count);
    
    int ageThreshold;
    printf("Enter age threshold to filter employees: ");
    scanf("%d", &ageThreshold);
    filterEmployeesByAge(employees, count, ageThreshold);

    return 0;
}