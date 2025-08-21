//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WAYPOINTS 10
#define MAX_ROUTE_POINTS 20

typedef struct waypoint {
  char name[20];
  int x;
  int y;
} waypoint;

typedef struct route {
  waypoint waypoints[MAX_WAYPOINTS];
  int num_waypoints;
  int route_points[MAX_ROUTE_POINTS];
  int num_route_points;
} route;

void generate_waypoint(waypoint *wp) {
  srand(time(NULL));
  wp->x = rand() % 1000;
  wp->y = rand() % 1000;
  strcpy(wp->name, "Waypoint ");
  sprintf(wp->name, "%d", wp->x);
  sprintf(wp->name, "%d", wp->y);
}

void generate_route(route *r) {
  r->num_waypoints = rand() % MAX_WAYPOINTS;
  for (int i = 0; i < r->num_waypoints; i++) {
    generate_waypoint(&r->waypoints[i]);
  }
  r->num_route_points = rand() % MAX_ROUTE_POINTS;
  for (int i = 0; i < r->num_route_points; i++) {
    r->route_points[i] = rand() % MAX_WAYPOINTS;
  }
}

int main() {
  waypoint wp;
  route r;
  generate_waypoint(&wp);
  generate_route(&r);
  printf("Waypoints:");
  for (int i = 0; i < r.num_waypoints; i++) {
    printf("\n%s (%d, %d)", r.waypoints[i].name, r.waypoints[i].x, r.waypoints[i].y);
  }
  printf("\nRoute Points:");
  for (int i = 0; i < r.num_route_points; i++) {
    printf("\n%d", r.route_points[i]);
  }
  return 0;
}