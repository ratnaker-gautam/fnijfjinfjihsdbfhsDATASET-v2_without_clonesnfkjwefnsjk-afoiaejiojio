//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_NAME_LENGTH 256
#define MAX_NUM_EMPLOYEES 1000

typedef struct employee {
  char name[MAX_NAME_LENGTH];
  uint32_t id;
  uint32_t salary;
} employee_t;

typedef struct company {
  char name[MAX_NAME_LENGTH];
  uint32_t num_employees;
  employee_t employees[MAX_NUM_EMPLOYEES];
} company_t;

int main() {
  // Create a new company
  company_t company;

  // Get the company's name
  printf("Enter the company's name: ");
  fgets(company.name, MAX_NAME_LENGTH, stdin);
  company.name[strlen(company.name) - 1] = '\0'; // Remove the newline character

  // Get the number of employees in the company
  printf("Enter the number of employees in the company: ");
  scanf("%u", &company.num_employees);

  // Get the employees' information
  for (uint32_t i = 0; i < company.num_employees; i++) {
    printf("Enter the name of employee %u: ", i + 1);
    fgets(company.employees[i].name, MAX_NAME_LENGTH, stdin);
    company.employees[i].name[strlen(company.employees[i].name) - 1] = '\0'; // Remove the newline character

    printf("Enter the ID of employee %u: ", i + 1);
    scanf("%u", &company.employees[i].id);

    printf("Enter the salary of employee %u: ", i + 1);
    scanf("%u", &company.employees[i].salary);
  }

  // Print the company's information
  printf("Company name: %s\n", company.name);
  printf("Number of employees: %u\n", company.num_employees);

  // Print the employees' information
  for (uint32_t i = 0; i < company.num_employees; i++) {
    printf("Employee %u:\n", i + 1);
    printf("  Name: %s\n", company.employees[i].name);
    printf("  ID: %u\n", company.employees[i].id);
    printf("  Salary: %u\n", company.employees[i].salary);
  }

  return 0;
}