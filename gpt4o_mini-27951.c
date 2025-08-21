//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define FIELD_SIZE 50

typedef struct {
    char name[FIELD_SIZE];
    int age;
    float salary;
} Employee;

void load_data(Employee employees[], int *count) {
    FILE *file = fopen("employees.txt", "r");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }
    *count = 0;
    while (fscanf(file, "%49s %d %f", employees[*count].name, &employees[*count].age, &employees[*count].salary) != EOF) {
        (*count)++;
        if (*count >= MAX_RECORDS) break;
    }
    fclose(file);
}

void save_data(Employee employees[], int count) {
    FILE *file = fopen("employees.txt", "w");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %d %.2f\n", employees[i].name, employees[i].age, employees[i].salary);
    }
    fclose(file);
}

void display_data(Employee employees[], int count) {
    printf("Employees List:\n");
    printf("Name\t\tAge\tSalary\n");
    printf("-------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10s\t%d\t%.2f\n", employees[i].name, employees[i].age, employees[i].salary);
    }
}

void sort_by_salary(Employee employees[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (employees[j].salary > employees[j + 1].salary) {
                Employee temp = employees[j];
                employees[j] = employees[j + 1];
                employees[j + 1] = temp;
            }
        }
    }
}

void filter_above_age(Employee employees[], int count, int age) {
    printf("\nEmployees above age %d:\n", age);
    printf("Name\t\tAge\tSalary\n");
    printf("-------------------------------\n");
    for (int i = 0; i < count; i++) {
        if (employees[i].age > age) {
            printf("%-10s\t%d\t%.2f\n", employees[i].name, employees[i].age, employees[i].salary);
        }
    }
}

void generate_report(Employee employees[], int count) {
    float total_salary = 0.0f;
    for (int i = 0; i < count; i++) {
        total_salary += employees[i].salary;
    }
    float average_salary = total_salary / count;

    printf("\nSalary Report:\n");
    printf("Total Employees: %d\n", count);
    printf("Total Salary: %.2f\n", total_salary);
    printf("Average Salary: %.2f\n", average_salary);
}

int main() {
    Employee employees[MAX_RECORDS];
    int count;

    load_data(employees, &count);
    display_data(employees, count);

    printf("\nSorting employees by salary...\n");
    sort_by_salary(employees, count);
    display_data(employees, count);

    int age_filter;
    printf("\nEnter age to filter employees above this age: ");
    scanf("%d", &age_filter);
    filter_above_age(employees, count, age_filter);

    generate_report(employees, count);

    return 0;
}