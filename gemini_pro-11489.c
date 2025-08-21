//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

// Define the maximum input length
#define MAX_INPUT_LENGTH 1024

// Function to check if a string is a valid integer
bool is_integer(char *str) {
  // Check if the string is empty
  if (str == NULL || str[0] == '\0') {
    return false;
  }

  // Check if the first character is a sign (+ or -)
  if (str[0] == '+' || str[0] == '-') {
    // Check if the remaining string is a valid integer
    return is_integer(str + 1);
  }

  // Check if the remaining string is a valid integer
  int i;
  for (i = 0; str[i] != '\0'; i++) {
    if (!isdigit(str[i])) {
      return false;
    }
  }

  return true;
}

// Function to check if a string is a valid floating point number
bool is_float(char *str) {
  // Check if the string is empty
  if (str == NULL || str[0] == '\0') {
    return false;
  }

  // Check if the first character is a sign (+ or -)
  if (str[0] == '+' || str[0] == '-') {
    // Check if the remaining string is a valid floating point number
    return is_float(str + 1);
  }

  // Check if the string contains a decimal point
  int i;
  int decimal_count = 0;
  for (i = 0; str[i] != '\0'; i++) {
    if (str[i] == '.') {
      decimal_count++;
    } else if (!isdigit(str[i])) {
      return false;
    }
  }

  // Check if the string contains more than one decimal point
  if (decimal_count > 1) {
    return false;
  }

  return true;
}

// Function to get a valid integer from the user
int get_integer(char *prompt) {
  // Prompt the user for input
  printf("%s: ", prompt);

  // Get the user's input
  char input[MAX_INPUT_LENGTH];
  fgets(input, MAX_INPUT_LENGTH, stdin);

  // Check if the input is a valid integer
  while (!is_integer(input)) {
    printf("Invalid input. Please enter a valid integer: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
  }

  // Convert the input to an integer
  return atoi(input);
}

// Function to get a valid floating point number from the user
float get_float(char *prompt) {
  // Prompt the user for input
  printf("%s: ", prompt);

  // Get the user's input
  char input[MAX_INPUT_LENGTH];
  fgets(input, MAX_INPUT_LENGTH, stdin);

  // Check if the input is a valid floating point number
  while (!is_float(input)) {
    printf("Invalid input. Please enter a valid floating point number: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
  }

  // Convert the input to a floating point number
  return atof(input);
}

// Main function
int main() {
  // Get a valid integer from the user
  int age = get_integer("Enter your age");

  // Get a valid floating point number from the user
  float height = get_float("Enter your height in meters");

  // Print the user's input
  printf("Your age is %d and your height is %f meters.\n", age, height);

  return 0;
}