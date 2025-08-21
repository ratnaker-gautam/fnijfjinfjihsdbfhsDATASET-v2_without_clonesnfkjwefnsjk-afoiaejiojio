//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    float salary;
} Employee;

void load_data(Employee *employees, int *count) {
    FILE *file = fopen("employees.csv", "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[100];
    *count = 0;
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%49[^,],%d,%f", employees[*count].name, &employees[*count].age, &employees[*count].salary);
        (*count)++;
    }
    fclose(file);
}

void display_employees(Employee *employees, int count) {
    printf("Employees Data:\n");
    printf("%-20s %-5s %-10s\n", "Name", "Age", "Salary");
    printf("-------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-5d %-10.2f\n", employees[i].name, employees[i].age, employees[i].salary);
    }
}

float calculate_average_salary(Employee *employees, int count) {
    float total_salary = 0.0;
    for (int i = 0; i < count; i++) {
        total_salary += employees[i].salary;
    }
    return total_salary / count;
}

void find_highest_paid(Employee *employees, int count) {
    float highest_salary = employees[0].salary;
    char highest_paid[50];
    strcpy(highest_paid, employees[0].name);

    for (int i = 1; i < count; i++) {
        if (employees[i].salary > highest_salary) {
            highest_salary = employees[i].salary;
            strcpy(highest_paid, employees[i].name);
        }
    }
    printf("Highest Paid Employee: %s with a salary of %.2f\n", highest_paid, highest_salary);
}

void find_age_distribution(Employee *employees, int count) {
    int age_distribution[10] = {0};

    for (int i = 0; i < count; i++) {
        if (employees[i].age < 20) {
            age_distribution[0]++;
        } else if (employees[i].age < 30) {
            age_distribution[1]++;
        } else if (employees[i].age < 40) {
            age_distribution[2]++;
        } else if (employees[i].age < 50) {
            age_distribution[3]++;
        } else if (employees[i].age < 60) {
            age_distribution[4]++;
        } else {
            age_distribution[5]++;
        }
    }

    printf("Age Distribution:\n");
    printf("  <20: %d\n", age_distribution[0]);
    printf("  20-29: %d\n", age_distribution[1]);
    printf("  30-39: %d\n", age_distribution[2]);
    printf("  40-49: %d\n", age_distribution[3]);
    printf("  50-59: %d\n", age_distribution[4]);
    printf("  60+: %d\n", age_distribution[5]);
}

int main() {
    Employee employees[100];
    int count = 0;

    load_data(employees, &count);
    display_employees(employees, count);

    float average_salary = calculate_average_salary(employees, count);
    printf("Average Salary: %.2f\n", average_salary);

    find_highest_paid(employees, count);
    find_age_distribution(employees, count);

    return 0;
}