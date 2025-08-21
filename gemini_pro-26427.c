//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define ROAD_LENGTH 1000
#define NUM_CARS 100
#define MAX_SPEED 100

struct car
{
  int position;
  int speed;
};

// Function declarations
void generate_traffic(struct car *cars);
void update_traffic(struct car *cars);
void draw_traffic(struct car *cars);

// Main function
int main()
{
  // Seed the random number generator
  srand(time(NULL));

  // Create an array of cars
  struct car cars[NUM_CARS];

  // Generate traffic
  generate_traffic(cars);

  // Update traffic
  update_traffic(cars);

  // Draw traffic
  draw_traffic(cars);

  return 0;
}

// Function to generate traffic
void generate_traffic(struct car *cars)
{
  for (int i = 0; i < NUM_CARS; i++)
  {
    // Set the position of the car
    cars[i].position = rand() % ROAD_LENGTH;

    // Set the speed of the car
    cars[i].speed = rand() % MAX_SPEED;
  }
}

// Function to update traffic
void update_traffic(struct car *cars)
{
  for (int i = 0; i < NUM_CARS; i++)
  {
    // Update the position of the car
    cars[i].position += cars[i].speed;

    // Wrap around the car if it reaches the end of the road
    if (cars[i].position >= ROAD_LENGTH)
    {
      cars[i].position = 0;
    }
  }
}

// Function to draw traffic
void draw_traffic(struct car *cars)
{
  // Clear the screen
  system("clear");

  // Draw the road
  for (int i = 0; i < ROAD_LENGTH; i++)
  {
    printf("=");
  }
  printf("\n");

  // Draw the cars
  for (int i = 0; i < NUM_CARS; i++)
  {
    // Draw the car at its current position
    printf("%c", 'C');
  }
  printf("\n");
}