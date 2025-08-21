//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    int age;
    float salary;
} Employee;

void initializeData(Employee *employees, int *count) {
    *count = 0;
    strcpy(employees[0].name, "Alice Johnson");
    strcpy(employees[0].email, "alice@example.com");
    employees[0].age = 30;
    employees[0].salary = 70000.50;
    (*count)++;

    strcpy(employees[1].name, "Bob Smith");
    strcpy(employees[1].email, "bob@example.com");
    employees[1].age = 45;
    employees[1].salary = 80000.00;
    (*count)++;

    strcpy(employees[2].name, "Charlie Brown");
    strcpy(employees[2].email, "charlie@example.com");
    employees[2].age = 29;
    employees[2].salary = 60000.75;
    (*count)++;
}

void displayEmployees(const Employee *employees, int count) {
    printf("Employee Records:\n");
    printf("--------------------------------------------------\n");
    printf("%-20s %-25s %-5s %-10s\n", "Name", "Email", "Age", "Salary");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-25s %-5d $%-9.2f\n", employees[i].name, employees[i].email, employees[i].age, employees[i].salary);
    }
    printf("--------------------------------------------------\n");
}

void filterBySalary(const Employee *employees, int count, float minSalary) {
    printf("\nEmployees with salary greater than %.2f:\n", minSalary);
    printf("--------------------------------------------------\n");
    printf("%-20s %-25s %-5s %-10s\n", "Name", "Email", "Age", "Salary");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        if (employees[i].salary > minSalary) {
            printf("%-20s %-25s %-5d $%-9.2f\n", employees[i].name, employees[i].email, employees[i].age, employees[i].salary);
        }
    }
    printf("--------------------------------------------------\n");
}

void sortEmployeesByAge(Employee *employees, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (employees[j].age > employees[j + 1].age) {
                Employee temp = employees[j];
                employees[j] = employees[j + 1];
                employees[j + 1] = temp;
            }
        }
    }
}

void saveToCSV(const Employee *employees, int count) {
    FILE *file = fopen("employees.csv", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    fprintf(file, "Name,Email,Age,Salary\n");
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%d,%.2f\n", employees[i].name, employees[i].email, employees[i].age, employees[i].salary);
    }
    fclose(file);
    printf("Data saved to employees.csv\n");
}

int main() {
    Employee employees[MAX_RECORDS];
    int count;

    initializeData(employees, &count);
    displayEmployees(employees, count);

    float salaryThreshold;
    printf("Enter a salary threshold to filter employees: ");
    scanf("%f", &salaryThreshold);
    filterBySalary(employees, count, salaryThreshold);

    sortEmployeesByAge(employees, count);
    printf("\nEmployees sorted by age:\n");
    displayEmployees(employees, count);

    saveToCSV(employees, count);

    return 0;
}