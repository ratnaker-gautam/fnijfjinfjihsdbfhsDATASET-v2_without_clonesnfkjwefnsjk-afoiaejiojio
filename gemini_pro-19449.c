//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road as a 2D array of cells
#define ROAD_WIDTH 10
#define ROAD_LENGTH 100
char road[ROAD_WIDTH][ROAD_LENGTH];

// Define the cars as a struct
typedef struct {
  int x; // The car's x-coordinate
  int y; // The car's y-coordinate
  int speed; // The car's speed
} car;

// Initialize the road
void init_road() {
  for (int i = 0; i < ROAD_WIDTH; i++) {
    for (int j = 0; j < ROAD_LENGTH; j++) {
      road[i][j] = ' ';
    }
  }
}

// Place a car on the road
void place_car(car *c) {
  c->x = rand() % ROAD_WIDTH;
  c->y = rand() % ROAD_LENGTH;
  c->speed = rand() % 10 + 1;
  road[c->x][c->y] = 'C';
}

// Move a car forward
void move_car(car *c) {
  c->y += c->speed;
  if (c->y >= ROAD_LENGTH) {
    c->y = 0;
  }
  road[c->x][c->y] = 'C';
}

// Draw the road
void draw_road() {
  for (int i = 0; i < ROAD_WIDTH; i++) {
    for (int j = 0; j < ROAD_LENGTH; j++) {
      printf("%c", road[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the road
  init_road();

  // Create a car
  car c;

  // Place the car on the road
  place_car(&c);

  // Move the car forward
  move_car(&c);

  // Draw the road
  draw_road();

  return 0;
}