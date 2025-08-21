//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    float salary;
} Employee;

void load_data(Employee *employees, int *count) {
    FILE *file = fopen("employee_data.csv", "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }
    
    char line[256];
    *count = 0;
    while (fgets(line, sizeof(line), file) && *count < MAX_ENTRIES) {
        sscanf(line, "%49[^,],%d,%f", employees[*count].name, &employees[*count].age, &employees[*count].salary);
        (*count)++;
    }
    
    fclose(file);
}

void display_employees(const Employee *employees, int count) {
    printf("Name\t\tAge\tSalary\n");
    printf("-------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-16s %d\t%.2f\n", employees[i].name, employees[i].age, employees[i].salary);
    }
}

void calculate_statistics(const Employee *employees, int count) {
    float total_salary = 0;
    int total_age = 0;

    for (int i = 0; i < count; i++) {
        total_salary += employees[i].salary;
        total_age += employees[i].age;
    }

    float average_salary = (count > 0) ? total_salary / count : 0;
    float average_age = (count > 0) ? total_age / count : 0;

    printf("\nStatistics:\n");
    printf("Total Employees: %d\n", count);
    printf("Average Age: %.2f\n", average_age);
    printf("Average Salary: %.2f\n", average_salary);
}

void export_above_average(const Employee *employees, int count, float average_salary) {
    FILE *file = fopen("above_average_salary.csv", "w");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "Name,Age,Salary\n");
    for (int i = 0; i < count; i++) {
        if (employees[i].salary > average_salary) {
            fprintf(file, "%s,%d,%.2f\n", employees[i].name, employees[i].age, employees[i].salary);
        }
    }
    
    fclose(file);
}

void filter_by_age(const Employee *employees, int count, int min_age) {
    printf("\nEmployees Older Than %d:\n", min_age);
    printf("Name\t\tAge\tSalary\n");
    printf("-------------------------------\n");

    for (int i = 0; i < count; i++) {
        if (employees[i].age > min_age) {
            printf("%-16s %d\t%.2f\n", employees[i].name, employees[i].age, employees[i].salary);
        }
    }
}

int main() {
    Employee employees[MAX_ENTRIES];
    int count;

    load_data(employees, &count);
    display_employees(employees, count);

    calculate_statistics(employees, count);

    float average_salary = 0;
    for (int i = 0; i < count; i++) {
        average_salary += employees[i].salary;
    }
    average_salary /= (count > 0) ? count : 1;

    export_above_average(employees, count, average_salary);

    int age_filter = 30;
    filter_by_age(employees, count, age_filter);
    
    printf("\nData mining completed successfully!\n");
    
    return EXIT_SUCCESS;
}