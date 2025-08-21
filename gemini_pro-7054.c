//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAYPOINTS 100

typedef struct {
  double lat;
  double lon;
  char name[50];
} waypoint_t;

typedef struct {
  waypoint_t waypoints[MAX_WAYPOINTS];
  int num_waypoints;
} route_t;

void print_route(route_t *route) {
  for (int i = 0; i < route->num_waypoints; i++) {
    printf("%s (%f, %f)\n", route->waypoints[i].name, route->waypoints[i].lat, route->waypoints[i].lon);
  }
}

int main() {
  // Create a new route
  route_t route;
  route.num_waypoints = 0;

  // Add some waypoints to the route
  waypoint_t waypoint1;
  waypoint1.lat = 40.7127;
  waypoint1.lon = -74.0059;
  strcpy(waypoint1.name, "Times Square");
  route.waypoints[route.num_waypoints++] = waypoint1;

  waypoint_t waypoint2;
  waypoint2.lat = 40.7068;
  waypoint2.lon = -73.9804;
  strcpy(waypoint2.name, "Empire State Building");
  route.waypoints[route.num_waypoints++] = waypoint2;

  waypoint_t waypoint3;
  waypoint3.lat = 40.6964;
  waypoint3.lon = -73.9758;
  strcpy(waypoint3.name, "Statue of Liberty");
  route.waypoints[route.num_waypoints++] = waypoint3;

  // Print the route
  print_route(&route);

  return 0;
}