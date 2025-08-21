//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

// Function to handle errors
void handle_error(const char *message) {
  printf("Error: %s\n", message);
  getchar(); // Pause the program to allow the user to read the error message
  exit(EXIT_FAILURE);
}

int main() {
  // Variables to store user input
  char name[MAX_LENGTH];
  int age;

  // Get the user's name and age
  printf("Enter your name: ");
  fgets(name, MAX_LENGTH, stdin);
  age = atoi(name);

  // Check for invalid input
  if (age < 0 || age > 100) {
    handle_error("Age must be a positive integer between 0 and 100");
  }

  // Do some calculations and check for errors
  int result = calculate_result(age);
  if (result < 0) {
    handle_error("Calculation failed");
  }

  // Print the result
  printf("Your result is: %d\n", result);

  return 0;
}

// Function to perform calculations and handle errors
int calculate_result(int age) {
  int result = age * 2;

  // Check for divide by zero error
  if (result == 0) {
    handle_error("Cannot divide by zero");
  }

  return result;
}