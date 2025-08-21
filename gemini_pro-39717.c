//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_RADIUS 6371.01

struct coordinate {
  double latitude;
  double longitude;
};

struct route {
  struct coordinate start;
  struct coordinate end;
  double distance;
};

struct route calculateRoute(struct coordinate start, struct coordinate end) {
  double lat1 = start.latitude * M_PI / 180.0;
  double lon1 = start.longitude * M_PI / 180.0;
  double lat2 = end.latitude * M_PI / 180.0;
  double lon2 = end.longitude * M_PI / 180.0;

  double dlat = lat2 - lat1;
  double dlon = lon2 - lon1;

  double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
  double c = 2 * atan2(sqrt(a), sqrt(1 - a));

  double distance = EARTH_RADIUS * c;

  struct route route = {start, end, distance};
  return route;
}

void printRoute(struct route route) {
  printf("Start: (%.6f, %.6f)\n", route.start.latitude, route.start.longitude);
  printf("End: (%.6f, %.6f)\n", route.end.latitude, route.end.longitude);
  printf("Distance: %.2f km\n", route.distance);
}

int main() {
  struct coordinate start = {37.7749, -122.4194};
  struct coordinate end = {37.7868, -122.4045};

  struct route route = calculateRoute(start, end);
  printRoute(route);

  return 0;
}