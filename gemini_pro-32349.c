//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Symbolic constants for error codes
#define ERR_OK 0
#define ERR_INVALID_INPUT 1
#define ERR_MATH_DOMAIN 2
#define ERR_MATH_RANGE 3
#define ERR_MEMORY_ALLOCATION 4

// Function prototypes
double calculate_area_of_circle(double radius);
int handle_error(int error_code);

// Main function
int main() {
  // Declare variables
  double radius;
  double area;
  int error_code;

  // Get the radius from the user
  printf("Enter the radius of the circle: ");
  scanf("%lf", &radius);

  // Calculate the area of the circle
  area = calculate_area_of_circle(radius);

  // Check for errors
  error_code = handle_error(error_code);

  // Print the area of the circle
  if (error_code == ERR_OK) {
    printf("The area of the circle is: %lf\n", area);
  } else {
    printf("An error occurred: %d\n", error_code);
  }

  return 0;
}

// Function to calculate the area of a circle
double calculate_area_of_circle(double radius) {
  // Check if the radius is valid
  if (radius <= 0) {
    return ERR_INVALID_INPUT;
  }

  // Calculate the area of the circle
  return M_PI * pow(radius, 2);
}

// Function to handle errors
int handle_error(int error_code) {
  switch (error_code) {
    case ERR_OK:
      return ERR_OK;
    case ERR_INVALID_INPUT:
      printf("Invalid input: the radius must be greater than 0.\n");
      return ERR_INVALID_INPUT;
    case ERR_MATH_DOMAIN:
      printf("Math domain error: the input is outside the domain of the function.\n");
      return ERR_MATH_DOMAIN;
    case ERR_MATH_RANGE:
      printf("Math range error: the result is outside the range of the function.\n");
      return ERR_MATH_RANGE;
    case ERR_MEMORY_ALLOCATION:
      printf("Memory allocation error: there is not enough memory to perform the calculation.\n");
      return ERR_MEMORY_ALLOCATION;
    default:
      printf("Unknown error: %d\n", error_code);
      return error_code;
  }
}