//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOCATIONS 100
#define MAX_ROUTES 100
#define MAX_SEGMENTS 100

typedef struct {
  double latitude;
  double longitude;
} Location;

typedef struct {
  int num_segments;
  Location segments[MAX_SEGMENTS];
} Route;

typedef struct {
  int num_locations;
  Location locations[MAX_LOCATIONS];
  int num_routes;
  Route routes[MAX_ROUTES];
} GPSData;

GPSData generate_data(int num_locations, int num_routes) {
  GPSData data;
  data.num_locations = num_locations;
  for (int i = 0; i < num_locations; i++) {
    data.locations[i].latitude = (double)rand() / RAND_MAX * 180 - 90;
    data.locations[i].longitude = (double)rand() / RAND_MAX * 360 - 180;
  }
  data.num_routes = num_routes;
  for (int i = 0; i < num_routes; i++) {
    data.routes[i].num_segments = rand() % 10 + 1;
    for (int j = 0; j < data.routes[i].num_segments; j++) {
      int start = rand() % num_locations;
      int end = rand() % num_locations;
      data.routes[i].segments[j] = data.locations[start];
      data.routes[i].segments[j].latitude =
          (data.locations[start].latitude + data.locations[end].latitude) / 2;
      data.routes[i].segments[j].longitude =
          (data.locations[start].longitude + data.locations[end].longitude) / 2;
    }
  }
  return data;
}

void print_data(GPSData data) {
  printf("Locations:\n");
  for (int i = 0; i < data.num_locations; i++) {
    printf("  %d: (%f, %f)\n", i, data.locations[i].latitude,
           data.locations[i].longitude);
  }
  printf("Routes:\n");
  for (int i = 0; i < data.num_routes; i++) {
    printf("  %d: %d segments\n", i, data.routes[i].num_segments);
    for (int j = 0; j < data.routes[i].num_segments; j++) {
      printf("    %d: (%f, %f)\n", j, data.routes[i].segments[j].latitude,
             data.routes[i].segments[j].longitude);
    }
  }
}

int main() {
  srand(time(NULL));
  GPSData data = generate_data(10, 5);
  print_data(data);
  return 0;
}