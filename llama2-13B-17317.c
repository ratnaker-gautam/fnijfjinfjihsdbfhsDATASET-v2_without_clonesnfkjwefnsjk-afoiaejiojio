//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Global variables
int my_age = 25;
double my_salary = 50000.99;
char my_name[] = "John Doe";

// Functions
int add_numbers(int x, int y) {
  return x + y;
}

double calculate_salary(double hours_worked) {
  return my_salary * hours_worked / 2;
}

void print_name() {
  printf("%s\n", my_name);
}

int main() {
  // Arithmetic operations
  int x = 10, y = 20;
  int result = add_numbers(x, y);
  printf("The sum of 10 and 20 is: %d\n", result);

  double hours_worked = 40;
  double salary = calculate_salary(hours_worked);
  printf("John earned %lf dollars today!\n", salary);

  // String manipulation
  char name[] = "Jane Doe";
  strcpy(name, "Jane Doe");
  printf("My name is now: %s\n", name);

  // Time manipulation
  time_t now = time(NULL);
  struct tm *current_time = localtime(&now);
  char current_time_str[] = "";
  strftime(current_time_str, sizeof(current_time_str), "%I:%M %p", current_time);
  printf("It's currently %s\n", current_time_str);

  // Miscellaneous
  if (my_age > 30) {
    printf("I'm over 30 years old\n");
  } else {
    printf("I'm still young and wild\n");
  }

  return 0;
}