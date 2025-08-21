//GEMINI-pro DATASET v1.0 Category: Educational ; Style: multivariable
#include <stdio.h>

// Define a struct to represent a point in 2D space
typedef struct {
  int x;
  int y;
} Point;

// Define a function to add two points
Point add_points(Point p1, Point p2) {
  Point result;
  result.x = p1.x + p2.x;
  result.y = p1.y + p2.y;
  return result;
}

// Define a function to subtract two points
Point subtract_points(Point p1, Point p2) {
  Point result;
  result.x = p1.x - p2.x;
  result.y = p1.y - p2.y;
  return result;
}

// Define a function to multiply two points
Point multiply_points(Point p1, Point p2) {
  Point result;
  result.x = p1.x * p2.x;
  result.y = p1.y * p2.y;
  return result;
}

// Define a function to divide two points
Point divide_points(Point p1, Point p2) {
  Point result;
  result.x = p1.x / p2.x;
  result.y = p1.y / p2.y;
  return result;
}

// Define a function to print a point
void print_point(Point p) {
  printf("(%d, %d)\n", p.x, p.y);
}

int main() {
  // Create two points
  Point p1 = {1, 2};
  Point p2 = {3, 4};

  // Add the two points
  Point sum = add_points(p1, p2);

  // Subtract the two points
  Point difference = subtract_points(p1, p2);

  // Multiply the two points
  Point product = multiply_points(p1, p2);

  // Divide the two points
  Point quotient = divide_points(p1, p2);

  // Print the sum
  print_point(sum);

  // Print the difference
  print_point(difference);

  // Print the product
  print_point(product);

  // Print the quotient
  print_point(quotient);

  return 0;
}