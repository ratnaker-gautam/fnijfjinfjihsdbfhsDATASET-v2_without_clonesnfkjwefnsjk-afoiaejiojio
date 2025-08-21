//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
  // Define a structure to store employee information
  typedef struct Employee
  {
    char name[20];
    int age;
    double salary;
  } Employee;

  // Create an array of employees
  Employee employees[10] = {
    {"John Doe", 25, 50000},
    {"Jane Doe", 30, 60000},
    {"Peter Pan", 16, 30000},
    {"Mary Poppins", 22, 40000},
    {"The Cat in the Hat", 40, 70000},
    {"Curious George", 28, 55000},
    {"Thomas Edison", 35, 80000},
    {"Albert Einstein", 45, 90000},
    {"Benjamin Franklin", 50, 65000},
    {"Abraham Lincoln", 42, 75000}
  };

  // Print employee information
  for (int i = 0; i < 10; i++)
  {
    printf("Name: %s\n", employees[i].name);
    printf("Age: %d\n", employees[i].age);
    printf("Salary: %.2lf\n", employees[i].salary);
    printf("\n");
  }

  // Calculate average salary
  double average_salary = 0;
  for (int i = 0; i < 10; i++)
  {
    average_salary += employees[i].salary;
  }
  average_salary /= 10;

  // Print average salary
  printf("Average salary: %.2lf\n", average_salary);

  return 0;
}