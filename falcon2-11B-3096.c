//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Initialize robot variables
  int x_pos = 0;
  int y_pos = 0;
  int x_vel = 0;
  int y_vel = 0;
  int turn_angle = 0;

  // Function to move robot forward
  void move_forward() {
    // Check if robot is already moving forward
    if (x_vel == 1 && y_vel == 0) {
      printf("Robot is already moving forward.\n");
      return;
    }

    // Set new velocity
    x_vel = 1;
    y_vel = 0;

    // Check if robot is at maximum speed
    if (x_vel == 255 && y_vel == 255) {
      printf("Robot is at maximum speed.\n");
      return;
    }

    // Set new velocity to maximum speed
    x_vel = 255;
    y_vel = 255;
  }

  // Function to move robot backward
  void move_backward() {
    // Check if robot is already moving backward
    if (x_vel == -1 && y_vel == 0) {
      printf("Robot is already moving backward.\n");
      return;
    }

    // Set new velocity
    x_vel = -1;
    y_vel = 0;

    // Check if robot is at minimum speed
    if (x_vel == -255 && y_vel == -255) {
      printf("Robot is at minimum speed.\n");
      return;
    }

    // Set new velocity to minimum speed
    x_vel = -255;
    y_vel = -255;
  }

  // Function to turn left
  void turn_left() {
    // Check if robot is already turning left
    if (turn_angle == 90) {
      printf("Robot is already turning left.\n");
      return;
    }

    // Set new turn angle
    turn_angle += 90;

    // Check if robot is at maximum turn angle
    if (turn_angle == 270) {
      printf("Robot is at maximum turn angle.\n");
      return;
    }
  }

  // Function to turn right
  void turn_right() {
    // Check if robot is already turning right
    if (turn_angle == 270) {
      printf("Robot is already turning right.\n");
      return;
    }

    // Set new turn angle
    turn_angle -= 90;

    // Check if robot is at minimum turn angle
    if (turn_angle == 0) {
      printf("Robot is at minimum turn angle.\n");
      return;
    }
  }

  // Function to stop robot
  void stop() {
    // Stop robot movement
    x_vel = 0;
    y_vel = 0;

    // Check if robot is at minimum speed
    if (x_vel == -255 && y_vel == -255) {
      printf("Robot is at minimum speed.\n");
      return;
    }
  }

  // Main robot movement loop
  while (1) {
    // Get user input
    printf("Enter a command: ");
    char command[100];
    scanf("%s", command);

    // Check user input
    if (strcmp(command, "forward") == 0) {
      move_forward();
    } else if (strcmp(command, "backward") == 0) {
      move_backward();
    } else if (strcmp(command, "left") == 0) {
      turn_left();
    } else if (strcmp(command, "right") == 0) {
      turn_right();
    } else if (strcmp(command, "stop") == 0) {
      stop();
    } else {
      printf("Invalid command.\n");
    }

    // Sleep for a second
    sleep(1);
  }

  return 0;
}