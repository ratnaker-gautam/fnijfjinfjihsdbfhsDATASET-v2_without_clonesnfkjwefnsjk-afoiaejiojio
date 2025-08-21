//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Robot's dimensions
#define ROBOT_WIDTH 10
#define ROBOT_HEIGHT 10

// Canvas dimensions
#define CANVAS_WIDTH 100
#define CANVAS_HEIGHT 100

// Robot's position
int robot_x = 0;
int robot_y = 0;

// Robot's orientation
double robot_angle = 0.0;

// Canvas
char canvas[CANVAS_WIDTH][CANVAS_HEIGHT];

// Function to draw the robot on the canvas
void draw_robot() {
  // Clear the canvas
  for (int i = 0; i < CANVAS_WIDTH; i++) {
    for (int j = 0; j < CANVAS_HEIGHT; j++) {
      canvas[i][j] = ' ';
    }
  }

  // Draw the robot's body
  for (int i = robot_x; i < robot_x + ROBOT_WIDTH; i++) {
    for (int j = robot_y; j < robot_y + ROBOT_HEIGHT; j++) {
      canvas[i][j] = '#';
    }
  }
}

// Function to move the robot forward
void move_forward(int distance) {
  // Calculate the new position of the robot
  robot_x += distance * cos(robot_angle);
  robot_y += distance * sin(robot_angle);

  // Wrap the robot around the canvas if it goes off the edge
  if (robot_x < 0) {
    robot_x = CANVAS_WIDTH - 1;
  } else if (robot_x >= CANVAS_WIDTH) {
    robot_x = 0;
  }
  if (robot_y < 0) {
    robot_y = CANVAS_HEIGHT - 1;
  } else if (robot_y >= CANVAS_HEIGHT) {
    robot_y = 0;
  }
}

// Function to turn the robot left
void turn_left(double angle) {
  // Add the angle to the robot's orientation
  robot_angle += angle;

  // Wrap the robot's orientation around the unit circle if it goes off the edge
  if (robot_angle < 0.0) {
    robot_angle += 2 * M_PI;
  } else if (robot_angle >= 2 * M_PI) {
    robot_angle -= 2 * M_PI;
  }
}

// Function to turn the robot right
void turn_right(double angle) {
  // Subtract the angle from the robot's orientation
  robot_angle -= angle;

  // Wrap the robot's orientation around the unit circle if it goes off the edge
  if (robot_angle < 0.0) {
    robot_angle += 2 * M_PI;
  } else if (robot_angle >= 2 * M_PI) {
    robot_angle -= 2 * M_PI;
  }
}

// Main function
int main() {
  // Initialize the canvas
  for (int i = 0; i < CANVAS_WIDTH; i++) {
    for (int j = 0; j < CANVAS_HEIGHT; j++) {
      canvas[i][j] = ' ';
    }
  }

  // Draw the robot on the canvas
  draw_robot();

  // Move the robot forward
  move_forward(10);

  // Turn the robot left
  turn_left(M_PI / 2);

  // Move the robot forward again
  move_forward(10);

  // Draw the robot on the canvas again
  draw_robot();

  // Print the canvas to the console
  for (int i = 0; i < CANVAS_WIDTH; i++) {
    for (int j = 0; j < CANVAS_HEIGHT; j++) {
      printf("%c", canvas[i][j]);
    }
    printf("\n");
  }

  return 0;
}