//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_LENGTH 256

typedef struct {
    char name[MAX_LENGTH];
    int age;
    float salary;
} Employee;

typedef struct {
    Employee employees[MAX_ENTRIES];
    int count;
} EmployeeList;

void initializeEmployeeList(EmployeeList *list) {
    list->count = 0;
}

void addEmployee(EmployeeList *list, const char *name, int age, float salary) {
    if (list->count < MAX_ENTRIES) {
        strncpy(list->employees[list->count].name, name, MAX_LENGTH);
        list->employees[list->count].age = age;
        list->employees[list->count].salary = salary;
        list->count++;
    } else {
        printf("Error: Cannot add more employees, list is full.\n");
    }
}

void displayEmployees(const EmployeeList *list) {
    printf("Employee List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("Name: %s, Age: %d, Salary: %.2f\n",
               list->employees[i].name, 
               list->employees[i].age, 
               list->employees[i].salary);
    }
}

float calculateAverageSalary(const EmployeeList *list) {
    if (list->count == 0) return 0;
    
    float total = 0;
    for (int i = 0; i < list->count; i++) {
        total += list->employees[i].salary;
    }
    return total / list->count;
}

void findHighestSalary(const EmployeeList *list) {
    if (list->count == 0) {
        printf("No employees to evaluate.\n");
        return;
    }

    Employee *highest = &list->employees[0];
    for (int i = 1; i < list->count; i++) {
        if (list->employees[i].salary > highest->salary) {
            highest = &list->employees[i];
        }
    }
    printf("Highest Salary:\nName: %s, Age: %d, Salary: %.2f\n",
           highest->name, highest->age, highest->salary);
}

void saveToCSV(const EmployeeList *list, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Could not open file %s for writing.\n", filename);
        return;
    }

    fprintf(file, "Name,Age,Salary\n"); // CSV Header
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s,%d,%.2f\n",
                list->employees[i].name, 
                list->employees[i].age, 
                list->employees[i].salary);
    }
    fclose(file);
    printf("Employee data saved to %s\n", filename);
}

int main() {
    EmployeeList employeeList;
    initializeEmployeeList(&employeeList);

    addEmployee(&employeeList, "Alice", 30, 60000.50);
    addEmployee(&employeeList, "Bob", 25, 55000.20);
    addEmployee(&employeeList, "Charlie", 40, 70000.00);
    addEmployee(&employeeList, "Diana", 35, 65000.00);
    addEmployee(&employeeList, "Eve", 28, 58000.75);

    displayEmployees(&employeeList);

    float averageSalary = calculateAverageSalary(&employeeList);
    printf("Average Salary: %.2f\n", averageSalary);

    findHighestSalary(&employeeList);

    saveToCSV(&employeeList, "employees.csv");

    return 0;
}