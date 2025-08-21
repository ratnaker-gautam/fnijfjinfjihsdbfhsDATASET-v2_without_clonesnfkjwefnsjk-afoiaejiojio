//Gemma-7B DATASET v1.0 Category: Database querying ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store employee information
struct Employee {
  char name[50];
  int employee_id;
  float salary;
  char department[50];
};

// Define a function to compare employees based on salary
int compare_employees(struct Employee *a, struct Employee *b) {
  return (int)(a->salary - b->salary);
}

// Function to find employees in a department
void find_employees_in_department(struct Employee *employees, int num_employees, char *department) {
  for (int i = 0; i < num_employees; i++) {
    if (strcmp(employees[i].department, department) == 0) {
      printf("%s, ", employees[i].name);
    }
  }
}

int main() {
  // Create an array of employees
  struct Employee employees[] = {
    {"John Doe", 1, 50000, "Sales"},
    {"Jane Doe", 2, 60000, "Marketing"},
    {"Peter Pan", 3, 40000, "Finance"},
    {"Mary Poppins", 4, 30000, "HR"}
  };

  // Find employees in the Sales department
  find_employees_in_department(employees, 4, "Sales");

  printf("\n");

  // Sort employees by salary in descending order
  qsort(employees, 4, sizeof(struct Employee), compare_employees);

  // Print sorted employees
  for (int i = 0; i < 4; i++) {
    printf("%s, ", employees[i].name);
  }

  printf("\n");

  return 0;
}