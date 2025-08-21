//GEMINI-pro DATASET v1.0 Category: Educational ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the shapes
#define CIRCLE 0
#define SQUARE 1
#define TRIANGLE 2

// Define the colors
#define RED 0
#define GREEN 1
#define BLUE 2

// Define the structure for a shape
typedef struct {
  int type;
  int color;
  int size;
} Shape;

// Create a random shape
Shape createRandomShape() {
  Shape shape;
  shape.type = rand() % 3;
  shape.color = rand() % 3;
  shape.size = rand() % 100;
  return shape;
}

// Print a shape
void printShape(Shape shape) {
  switch (shape.type) {
    case CIRCLE:
      printf("Circle");
      break;
    case SQUARE:
      printf("Square");
      break;
    case TRIANGLE:
      printf("Triangle");
      break;
  }
  printf(" ");
  switch (shape.color) {
    case RED:
      printf("Red");
      break;
    case GREEN:
      printf("Green");
      break;
    case BLUE:
      printf("Blue");
      break;
  }
  printf(" ");
  printf("%d\n", shape.size);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create 10 random shapes
  Shape shapes[10];
  for (int i = 0; i < 10; i++) {
    shapes[i] = createRandomShape();
  }

  // Print the shapes
  for (int i = 0; i < 10; i++) {
    printShape(shapes[i]);
  }

  return 0;
}