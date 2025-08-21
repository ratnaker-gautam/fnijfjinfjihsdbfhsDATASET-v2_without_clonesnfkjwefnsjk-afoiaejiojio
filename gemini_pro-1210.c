//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

// Define the car's state
enum car_state {
  OFF,
  FORWARD,
  BACKWARD,
  LEFT,
  RIGHT
};

// Define the car's speed
enum car_speed {
  STOP,
  SLOW,
  MEDIUM,
  FAST
};

// Create a struct to represent the car
struct car {
  enum car_state state;
  enum car_speed speed;
  int x;
  int y;
};

// Create a function to initialize the car
void init_car(struct car *car) {
  car->state = OFF;
  car->speed = STOP;
  car->x = 0;
  car->y = 0;
}

// Create a function to set the car's state
void set_car_state(struct car *car, enum car_state state) {
  car->state = state;
}

// Create a function to set the car's speed
void set_car_speed(struct car *car, enum car_speed speed) {
  car->speed = speed;
}

// Create a function to move the car forward
void move_car_forward(struct car *car) {
  if (car->state == FORWARD) {
    car->y += car->speed;
  }
}

// Create a function to move the car backward
void move_car_backward(struct car *car) {
  if (car->state == BACKWARD) {
    car->y -= car->speed;
  }
}

// Create a function to move the car left
void move_car_left(struct car *car) {
  if (car->state == LEFT) {
    car->x -= car->speed;
  }
}

// Create a function to move the car right
void move_car_right(struct car *car) {
  if (car->state == RIGHT) {
    car->x += car->speed;
  }
}

// Create a function to print the car's state
void print_car_state(struct car *car) {
  printf("State: %s\n", car->state == OFF ? "OFF" : car->state == FORWARD ? "FORWARD" : car->state == BACKWARD ? "BACKWARD" : car->state == LEFT ? "LEFT" : "RIGHT");
  printf("Speed: %s\n", car->speed == STOP ? "STOP" : car->speed == SLOW ? "SLOW" : car->speed == MEDIUM ? "MEDIUM" : "FAST");
  printf("Position: (%d, %d)\n", car->x, car->y);
}

// Main function
int main() {
  // Create a car
  struct car car;

  // Initialize the car
  init_car(&car);

  // Set the car's state to FORWARD
  set_car_state(&car, FORWARD);

  // Set the car's speed to MEDIUM
  set_car_speed(&car, MEDIUM);

  // Move the car forward
  move_car_forward(&car);

  // Print the car's state
  print_car_state(&car);

  return 0;
}