//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: recursive
#include <stdio.h>

// Function to move the drone forward.
void forward(int distance) {
  // Base case: If the distance is 0, stop moving.
  if (distance == 0) {
    return;
  }

  // Recursive case: Move forward 1 unit and recursively call the function with the remaining distance.
  printf("Moving forward 1 unit.\n");
  forward(distance - 1);
}

// Function to move the drone backward.
void backward(int distance) {
  // Base case: If the distance is 0, stop moving.
  if (distance == 0) {
    return;
  }

  // Recursive case: Move backward 1 unit and recursively call the function with the remaining distance.
  printf("Moving backward 1 unit.\n");
  backward(distance - 1);
}

// Function to move the drone left.
void left(int distance) {
  // Base case: If the distance is 0, stop moving.
  if (distance == 0) {
    return;
  }

  // Recursive case: Move left 1 unit and recursively call the function with the remaining distance.
  printf("Moving left 1 unit.\n");
  left(distance - 1);
}

// Function to move the drone right.
void right(int distance) {
  // Base case: If the distance is 0, stop moving.
  if (distance == 0) {
    return;
  }

  // Recursive case: Move right 1 unit and recursively call the function with the remaining distance.
  printf("Moving right 1 unit.\n");
  right(distance - 1);
}

// Function to take off the drone.
void take_off() {
  printf("Taking off.\n");
}

// Function to land the drone.
void land() {
  printf("Landing.\n");
}

// Main function.
int main() {
  // Take off the drone.
  take_off();

  // Move the drone forward 10 units.
  forward(10);

  // Move the drone backward 5 units.
  backward(5);

  // Move the drone left 3 units.
  left(3);

  // Move the drone right 2 units.
  right(2);

  // Land the drone.
  land();

  return 0;
}