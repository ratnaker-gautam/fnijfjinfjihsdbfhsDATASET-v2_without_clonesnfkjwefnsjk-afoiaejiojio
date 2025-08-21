//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_WAYPOINTS 10

typedef struct Waypoint {
  char name[20];
  double x, y, z;
  double bearing, distance;
  struct Waypoint* next;
} Waypoint;

void initialize_waypoint(Waypoint* waypoint, char* name, double x, double y, double z) {
  strcpy(waypoint->name, name);
  waypoint->x = x;
  waypoint->y = y;
  waypoint->z = z;
  waypoint->bearing = 0.0;
  waypoint->distance = 0.0;
  waypoint->next = NULL;
}

void calculate_waypoint(Waypoint* current, Waypoint* destination) {
  double dx = destination->x - current->x;
  double dy = destination->y - current->y;
  double dz = destination->z - current->z;
  double distance = sqrt(dx * dx + dy * dy + dz * dz);
  double bearing = atan2(dy, dx) * 180.0 / M_PI;
  current->distance = distance;
  current->bearing = bearing;
}

int main() {
  time_t t = time(NULL);
  srand(t);

  // Create a list of waypoints
  Waypoint* waypoints = NULL;
  initialize_waypoint(&waypoints, "The Old Road", -122.4194, 37.7749, 0.0);
  initialize_waypoint(&waypoints, "The Bridge", -122.4193, 37.7750, 10.0);
  initialize_waypoint(&waypoints, "The City Center", -122.4192, 37.7751, 20.0);
  initialize_waypoint(&waypoints, "The Fountain", -122.4191, 37.7752, 30.0);

  // Calculate the distance and bearing to each waypoint from the current position
  calculate_waypoint(&waypoints, &waypoints->next);
  calculate_waypoint(&waypoints->next, &waypoints->next->next);

  // Print the results
  for (Waypoint* current = waypoints; current; current = current->next) {
    printf("%s: Distance: %.2f, Bearing: %.2f\n", current->name, current->distance, current->bearing);
  }

  return 0;
}