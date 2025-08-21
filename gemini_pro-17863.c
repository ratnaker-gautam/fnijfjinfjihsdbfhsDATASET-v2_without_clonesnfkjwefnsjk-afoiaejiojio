//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 10

typedef struct {
  char name[50];
  int age;
  double salary;
} Employee;

Employee employees[MAX_ROWS];
int num_employees = 0;

void add_employee(char *name, int age, double salary) {
  if (num_employees >= MAX_ROWS) {
    printf("Error: Database is full.\n");
    return;
  }

  strcpy(employees[num_employees].name, name);
  employees[num_employees].age = age;
  employees[num_employees].salary = salary;

  num_employees++;
}

void print_employees() {
  for (int i = 0; i < num_employees; i++) {
    printf("%s, %d, %.2f\n", employees[i].name, employees[i].age, employees[i].salary);
  }
}

void search_employees(char *name) {
  for (int i = 0; i < num_employees; i++) {
    if (strcmp(employees[i].name, name) == 0) {
      printf("Found employee: %s, %d, %.2f\n", employees[i].name, employees[i].age, employees[i].salary);
      return;
    }
  }

  printf("Employee not found.\n");
}

int main() {
  add_employee("John Doe", 30, 50000.00);
  add_employee("Jane Doe", 25, 40000.00);
  add_employee("Bob Smith", 40, 60000.00);

  print_employees();

  search_employees("Jane Doe");

  return 0;
}