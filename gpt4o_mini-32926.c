//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMPLOYEES 100

// Structure to represent an Employee
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    float salary;
} Employee;

// Structure to represent a Company
typedef struct {
    Employee employees[MAX_EMPLOYEES];
    int count;
} Company;

// Function prototypes
void addEmployee(Company* company, int id, const char* name, float salary);
void displayEmployees(const Company* company);
float calculateAverageSalary(const Company* company);

// Main function
int main() {
    Company company;
    company.count = 0;

    // Adding employees
    addEmployee(&company, 1, "Alice", 55000.5);
    addEmployee(&company, 2, "Bob", 65000.75);
    addEmployee(&company, 3, "Charlie", 72000);
    addEmployee(&company, 4, "David", 48000.25);
    
    // Displaying employees
    printf("Employees in the company:\n");
    displayEmployees(&company);
    
    // Calculating and displaying average salary
    float avgSalary = calculateAverageSalary(&company);
    printf("Average Salary: %.2f\n", avgSalary);

    return 0;
}

// Function to add an employee to the company
void addEmployee(Company* company, int id, const char* name, float salary) {
    if (company->count >= MAX_EMPLOYEES) {
        printf("Cannot add more employees. Maximum limit reached.\n");
        return;
    }
    company->employees[company->count].id = id;
    strncpy(company->employees[company->count].name, name, MAX_NAME_LENGTH);
    company->employees[company->count].salary = salary;
    company->count++;
}

// Function to display all employees
void displayEmployees(const Company* company) {
    for (int i = 0; i < company->count; i++) {
        printf("ID: %d, Name: %s, Salary: %.2f\n", 
            company->employees[i].id, 
            company->employees[i].name, 
            company->employees[i].salary);
    }
}

// Function to calculate the average salary of all employees
float calculateAverageSalary(const Company* company) {
    if (company->count == 0) {
        return 0;  // Avoid division by zero
    }
    float totalSalary = 0;
    for (int i = 0; i < company->count; i++) {
        totalSalary += company->employees[i].salary;
    }
    return totalSalary / company->count;
}