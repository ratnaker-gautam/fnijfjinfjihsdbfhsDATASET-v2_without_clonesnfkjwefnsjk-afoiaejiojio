//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: invasive
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAP_SIZE 100
#define MAX_WAYPOINTS 10

typedef struct waypoint {
  int x;
  int y;
  char name[20];
} waypoint;

waypoint waypoints[MAX_WAYPOINTS];

void initializeWaypoints() {
  for (int i = 0; i < MAX_WAYPOINTS; i++) {
    waypoints[i].x = -1;
    waypoints[i].y = -1;
  }
}

void plotWaypoints() {
  for (int i = 0; i < MAX_WAYPOINTS; i++) {
    if (waypoints[i].x != -1 && waypoints[i].y != -1) {
      printf("(");
      printf("%d", waypoints[i].x);
      printf(", ");
      printf("%d", waypoints[i].y);
      printf(")\n");
    }
  }
}

int main() {
  initializeWaypoints();

  // Add some waypoints
  waypoints[0].x = 10;
  waypoints[0].y = 10;
  strcpy(waypoints[0].name, "Home");

  waypoints[1].x = 20;
  waypoints[1].y = 20;
  strcpy(waypoints[1].name, "Work");

  waypoints[2].x = 30;
  waypoints[2].y = 30;
  strcpy(waypoints[2].name, "School");

  plotWaypoints();

  return 0;
}