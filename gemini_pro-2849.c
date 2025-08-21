//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare the car structure
typedef struct {
  int x;
  int y;
  int speed;
  int direction;
} car;

// Initialize the car
car init_car() {
  car c;
  c.x = 0;
  c.y = 0;
  c.speed = 0;
  c.direction = 0;
  return c;
}

// Display the car
void display_car(car c) {
  printf("Car is at (%d, %d)\n", c.x, c.y);
  printf("Car is facing %d degrees\n", c.direction);
  printf("Car is traveling at %d mph\n", c.speed);
}

// Update the car's position
void update_car(car *c, int command) {
  switch (command) {
  case 'w':
    c->y += c->speed;
    break;
  case 'a':
    c->x -= c->speed;
    break;
  case 's':
    c->y -= c->speed;
    break;
  case 'd':
    c->x += c->speed;
    break;
  case 'q':
    c->speed = 0;
    break;
  case 'e':
    c->speed += 1;
    break;
  case 'r':
    c->direction += 90;
    break;
  case 'f':
    c->direction -= 90;
    break;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the car
  car c = init_car();

  // Display the car
  display_car(c);

  // Get the user's input
  char command;
  while ((command = getchar()) != 'x') {
    // Update the car's position
    update_car(&c, command);

    // Display the car
    display_car(c);
  }

  return 0;
}