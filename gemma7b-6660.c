//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WAYPOINTS 10

typedef struct waypoint {
  int x;
  int y;
  char name[20];
} waypoint;

waypoint waypoints[MAX_WAYPOINTS];

void initializeWaypoints() {
  waypoints[0].x = 10;
  waypoints[0].y = 20;
  strcpy(waypoints[0].name, "Home");

  waypoints[1].x = 30;
  waypoints[1].y = 40;
  strcpy(waypoints[1].name, "Office");

  waypoints[2].x = 50;
  waypoints[2].y = 60;
  strcpy(waypoints[2].name, "School");
}

int main() {
  initializeWaypoints();

  // Simulate GPS reception
  int currentX = rand() % 100;
  int currentY = rand() % 100;

  // Calculate distance to each waypoint
  int distances[MAX_WAYPOINTS];
  for (int i = 0; i < MAX_WAYPOINTS; i++) {
    distances[i] = abs(waypoints[i].x - currentX) + abs(waypoints[i].y - currentY);
  }

  // Find the closest waypoint
  int closestIndex = 0;
  for (int i = 1; i < MAX_WAYPOINTS; i++) {
    if (distances[i] < distances[closestIndex]) {
      closestIndex = i;
    }
  }

  // Display the closest waypoint
  printf("The closest waypoint is: %s\n", waypoints[closestIndex].name);

  return 0;
}