//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Drone controls
#define UP    'w'
#define DOWN  's'
#define LEFT  'a'
#define RIGHT 'd'
#define ASCEND   'i'
#define DESCEND 'k'
#define STOP   ' '

// Drone status
#define IDLE   0
#define FLYING 1
#define LANDED 2

// Function prototypes
void takeoff();
void land();
void move(char direction);
void print_status();

// Global variables
int status = IDLE;

int main() {
  // Main control loop
  while (1) {
    // Get user input
    char input = getchar();

    // Process user input
    switch (input) {
      case UP:
        move(UP);
        break;
      case DOWN:
        move(DOWN);
        break;
      case LEFT:
        move(LEFT);
        break;
      case RIGHT:
        move(RIGHT);
        break;
      case ASCEND:
        move(ASCEND);
        break;
      case DESCEND:
        move(DESCEND);
        break;
      case STOP:
        land();
        break;
      default:
        printf("Invalid input\n");
        break;
    }

    // Print drone status
    print_status();
  }

  return 0;
}

// Take off the drone
void takeoff() {
  if (status == IDLE) {
    printf("Taking off...\n");
    status = FLYING;
  } else {
    printf("Drone is already flying\n");
  }
}

// Land the drone
void land() {
  if (status == FLYING) {
    printf("Landing...\n");
    status = LANDED;
  } else {
    printf("Drone is already landed\n");
  }
}

// Move the drone in a specified direction
void move(char direction) {
  if (status == FLYING) {
    printf("Moving %c\n", direction);
  } else {
    printf("Drone is not flying\n");
  }
}

// Print the drone status
void print_status() {
  switch (status) {
    case IDLE:
      printf("Drone is idle\n");
      break;
    case FLYING:
      printf("Drone is flying\n");
      break;
    case LANDED:
      printf("Drone is landed\n");
      break;
  }
}