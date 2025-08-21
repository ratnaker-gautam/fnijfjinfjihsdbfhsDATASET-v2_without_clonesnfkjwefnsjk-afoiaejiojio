//Gemma-7B DATASET v1.0 Category: Database querying ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Employee
{
    char name[MAX_SIZE];
    int age;
    double salary;
} Employee;

int main()
{
    Employee employees[10] = {
        {"John Doe", 25, 50000},
        {"Jane Doe", 30, 60000},
        {"Peter Pan", 20, 40000},
        {"Mary Poppins", 22, 30000},
        {"The Cat in the Hat", 28, 45000},
        {"Mr. Burns", 50, 70000},
        {"Homer Simpson", 40, 65000},
        {"Bart Simpson", 10, 20000},
        {"Lisa Simpson", 12, 25000},
        {"Maggie Simpson", 2, 10000}
    };

    // Querying employees by age
    int age_query = 25;
    for (int i = 0; i < 10; i++)
    {
        if (employees[i].age == age_query)
        {
            printf("Name: %s, Age: %d, Salary: %.2lf\n", employees[i].name, employees[i].age, employees[i].salary);
        }
    }

    // Querying employees by salary
    double salary_query = 50000;
    for (int i = 0; i < 10; i++)
    {
        if (employees[i].salary == salary_query)
        {
            printf("Name: %s, Age: %d, Salary: %.2lf\n", employees[i].name, employees[i].age, employees[i].salary);
        }
    }

    return 0;
}