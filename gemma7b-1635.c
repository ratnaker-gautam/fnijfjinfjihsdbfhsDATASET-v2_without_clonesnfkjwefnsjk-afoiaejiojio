//Gemma-7B DATASET v1.0 Category: Database querying ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store employee information
typedef struct Employee
{
    char name[50];
    int employee_id;
    double salary;
    char department[50];
} Employee;

// Function to compare employees based on salary
int compare_employees(Employee* a, Employee* b)
{
    return (int) (a->salary - b->salary);
}

// Function to find employees in a department
void find_employees_in_department(Employee* employees, int num_employees, char* department)
{
    for (int i = 0; i < num_employees; i++)
    {
        if (strcmp(employees[i].department, department) == 0)
        {
            printf("%s\n", employees[i].name);
        }
    }
}

int main()
{
    // Create an array of employees
    Employee employees[] =
    {
        {"John Doe", 1, 50000, "Sales"},
        {"Jane Doe", 2, 60000, "Marketing"},
        {"Peter Pan", 3, 40000, "IT"},
        {"Mary Poppins", 4, 30000, "HR"},
        {"The Wizard of Oz", 5, 70000, "Finance"}
    };

    // Number of employees
    int num_employees = 5;

    // Find employees in the Sales department
    find_employees_in_department(employees, num_employees, "Sales");

    // Sort employees by salary in descending order
    qsort(employees, num_employees, sizeof(Employee), compare_employees);

    // Print sorted employees
    for (int i = 0; i < num_employees; i++)
    {
        printf("%s\n", employees[i].name);
    }

    return 0;
}