//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the robot's dimensions
#define ROBOT_WIDTH 10
#define ROBOT_HEIGHT 10

// Define the robot's position and orientation
double robot_x = 0;
double robot_y = 0;
double robot_theta = 0;

// Define the robot's movement parameters
double robot_speed = 1;
double robot_turn_rate = 1;

// Define the map dimensions
#define MAP_WIDTH 100
#define MAP_HEIGHT 100

// Define the map obstacles
int map[MAP_WIDTH][MAP_HEIGHT];

// Initialize the map
void init_map() {
  for (int i = 0; i < MAP_WIDTH; i++) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
      map[i][j] = 0;
    }
  }
}

// Set an obstacle on the map
void set_obstacle(int x, int y) {
  map[x][y] = 1;
}

// Check if the robot is colliding with an obstacle
int is_colliding() {
  for (int i = 0; i < ROBOT_WIDTH; i++) {
    for (int j = 0; j < ROBOT_HEIGHT; j++) {
      int x = robot_x + i;
      int y = robot_y + j;
      if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT || map[x][y] == 1) {
        return 1;
      }
    }
  }
  return 0;
}

// Move the robot forward
void move_forward() {
  robot_x += robot_speed * cos(robot_theta);
  robot_y += robot_speed * sin(robot_theta);
  if (is_colliding()) {
    robot_x -= robot_speed * cos(robot_theta);
    robot_y -= robot_speed * sin(robot_theta);
  }
}

// Turn the robot left
void turn_left() {
  robot_theta -= robot_turn_rate;
}

// Turn the robot right
void turn_right() {
  robot_theta += robot_turn_rate;
}

// Print the robot's position and orientation
void print_robot() {
  printf("Robot position: (%f, %f)\n", robot_x, robot_y);
  printf("Robot orientation: %f\n", robot_theta);
}

// Main function
int main() {
  // Initialize the map
  init_map();

  // Set an obstacle on the map
  set_obstacle(50, 50);

  // Move the robot forward
  move_forward();

  // Turn the robot left
  turn_left();

  // Move the robot forward
  move_forward();

  // Turn the robot right
  turn_right();

  // Print the robot's position and orientation
  print_robot();

  return 0;
}