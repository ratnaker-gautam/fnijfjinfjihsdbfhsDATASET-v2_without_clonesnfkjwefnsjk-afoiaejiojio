//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the robot's movement directions
#define FORWARD 1
#define BACKWARD -1
#define LEFT -2
#define RIGHT 2

// Define the robot's sensor readings
#define OBSTACLE 1
#define CLEAR 0

// Define the robot's state
#define EXPLORING 1
#define RETURNING 2
#define FINISHED 3

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maximum number of steps the robot can take
#define MAX_STEPS 100

// Create the maze
int maze[MAZE_WIDTH][MAZE_HEIGHT] = {
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 0, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Create the robot
struct robot {
  int x;
  int y;
  int direction;
  int state;
  int steps;
};

// Initialize the robot
struct robot robot = {
  .x = 1,
  .y = 1,
  .direction = FORWARD,
  .state = EXPLORING,
  .steps = 0
};

// Print the maze
void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

// Print the robot's position
void print_robot() {
  printf("Robot is at (%d, %d)\n", robot.x, robot.y);
}

// Get the sensor reading in the robot's current direction
int get_sensor_reading() {
  switch (robot.direction) {
    case FORWARD:
      return maze[robot.x][robot.y + 1];
    case BACKWARD:
      return maze[robot.x][robot.y - 1];
    case LEFT:
      return maze[robot.x - 1][robot.y];
    case RIGHT:
      return maze[robot.x + 1][robot.y];
  }
}

// Turn the robot left or right
void turn(int direction) {
  robot.direction += direction;
  if (robot.direction < LEFT) {
    robot.direction = RIGHT;
  } else if (robot.direction > RIGHT) {
    robot.direction = LEFT;
  }
}

// Move the robot forward or backward
void move(int direction) {
  switch (direction) {
    case FORWARD:
      robot.y += 1;
      break;
    case BACKWARD:
      robot.y -= 1;
      break;
    case LEFT:
      robot.x -= 1;
      break;
    case RIGHT:
      robot.x += 1;
      break;
  }
}

// Explore the maze
void explore() {
  // Get the sensor reading in the robot's current direction
  int sensor_reading = get_sensor_reading();

  // If the sensor reading is clear, move forward
  if (sensor_reading == CLEAR) {
    move(robot.direction);
  }
  // If the sensor reading is an obstacle, turn left or right
  else if (sensor_reading == OBSTACLE) {
    turn(rand() % 2 == 0 ? LEFT : RIGHT);
  }

  // Increment the number of steps the robot has taken
  robot.steps++;

  // If the robot has taken more than the maximum number of steps, stop exploring
  if (robot.steps > MAX_STEPS) {
    robot.state = FINISHED;
  }
}

// Return to the starting position
void return_to_start() {
  // If the robot is not facing the starting position, turn to face it
  if (robot.direction != FORWARD) {
    turn(LEFT);
  }

  // Move back to the starting position
  while (robot.x != 1 || robot.y != 1) {
    move(robot.direction);
  }

  // Stop returning to the starting position
  robot.state = FINISHED;
}

// Main function
int main() {
  // Print the initial maze and robot position
  print_maze();
  print_robot();

  // Explore the maze until the robot has finished exploring or returning to the starting position
  while (robot.state != FINISHED) {
    switch (robot.state) {
      case EXPLORING:
        explore();
        break;
      case RETURNING:
        return_to_start();
        break;
    }

    // Print the updated maze and robot position
    print_maze();
    print_robot();
  }

  // Print the final maze and robot position
  print_maze();
  print_robot();

  return 0;
}