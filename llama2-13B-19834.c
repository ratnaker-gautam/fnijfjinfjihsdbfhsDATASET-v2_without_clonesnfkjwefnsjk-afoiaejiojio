//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum size of the grid
#define GRID_SIZE 10

// Define the line color and thickness
#define LINE_COLOR "#00FF00"
#define LINE_THICKNESS 2

// Define the circle color and size
#define CIRCLE_COLOR "#FF0000"
#define CIRCLE_SIZE 5

// Define the grid coordinates
int grid_x[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
int grid_y[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

// Define the circle coordinates
int circle_x = 5;
int circle_y = 5;

// Define the grid dimensions
int grid_width = GRID_SIZE;
int grid_height = GRID_SIZE;

// Define the circle radius
float circle_radius = CIRCLE_SIZE / 2;

// Function to draw the grid
void draw_grid(void) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (i == 0 || j == 0 || i == GRID_SIZE - 1 || j == GRID_SIZE - 1) {
        // Draw a line at the edge of the grid
        printf(",\033[38;5;%d;%d]", LINE_COLOR, LINE_THICKNESS);
      } else {
        // Draw a line between two grid points
        printf(",%c", ' ');
      }
    }
    printf("\n");
  }
}

// Function to draw the circle
void draw_circle(void) {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      // Calculate the distance from the circle center to the grid point
      float distance = sqrt((circle_x - grid_x[i]) * (circle_x - grid_x[i]) +
                                   (circle_y - grid_y[j]) * (circle_y - grid_y[j]));

      // Check if the point is inside the circle
      if (distance <= circle_radius) {
        // Draw a filled circle at the grid point
        printf("\033[48;5;%d;%d]", CIRCLE_COLOR, CIRCLE_SIZE);
      } else {
        // Draw an empty circle at the grid point
        printf(",\033[48;5;%d;%d]", "#FFFFFF", 1);
      }
    }
    printf("\n");
  }
}

// Function to draw the grid and the circle
void draw(void) {
  draw_grid();
  draw_circle();
}

int main(void) {
  // Initialize the grid and the circle
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid_x[i] = i * (GRID_SIZE - 1) / 2;
      grid_y[j] = j * (GRID_SIZE - 1) / 2;
    }
  }
  circle_x = 5;
  circle_y = 5;

  // Draw the grid and the circle
  draw();

  return 0;
}