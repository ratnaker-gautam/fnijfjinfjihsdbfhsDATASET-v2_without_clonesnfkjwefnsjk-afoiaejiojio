//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main()
{
  system("clear");
  srand(time(NULL));

  // GPS coordinates
  double lat = rand() % 180 - 90;
  double lng = rand() % 360 - 180;

  // Map dimensions
  int x_max = 1000;
  int y_max = 1000;

  // Car position
  int x = rand() % x_max;
  int y = rand() % y_max;

  // Directions
  int direction = rand() % 4;

  switch (direction)
  {
    case 0:
      x++;
      printf("Driving North...\n");
      break;
    case 1:
      x--;
      printf("Driving South...\n");
      break;
    case 2:
      y++;
      printf("Driving East...\n");
      break;
    case 3:
      y--;
      printf("Driving West...\n");
      break;
  }

  // Display current location
  printf("Current position: (%f, %f)\n", lat, lng);

  // Display direction
  printf("Direction: %s\n", direction);

  // Display map
  printf("Map:\n");
  for (int i = 0; i < y_max; i++)
  {
    for (int j = 0; j < x_max; j++)
    {
      if (x == j && y == i)
      {
        printf("X");
      }
      else
      {
        printf(".");
      }
    }
    printf("\n");
  }

  return 0;
}