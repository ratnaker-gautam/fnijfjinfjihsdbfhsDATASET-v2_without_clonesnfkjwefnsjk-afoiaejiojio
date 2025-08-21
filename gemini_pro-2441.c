//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define   PI  3.14159265358979323846   // pi
#define   MIN(a,b) ((a)<(b)?(a):(b))
#define   MAX(a,b) ((a)>(b)?(a):(b))
#define   EARTH_RADIUS  6371.009
#define   LATITUDE_SCALE (1.0 / (2.0 * PI * EARTH_RADIUS))
#define   LONGITUDE_SCALE (1.0 / (2.0 * PI * EARTH_RADIUS * cos(0)))

typedef struct {
  double latitude;
  double longitude;
  double speed;
  double heading;
} Location;

Location create_location(double latitude, double longitude,
                                double speed, double heading) {
  Location location;
  location.latitude = latitude;
  location.longitude = longitude;
  location.speed = speed;
  location.heading = heading;
  return location;
}

Location update_location(Location location, double dt) {
  double dx = dt * cos(location.heading) * location.speed * LONGITUDE_SCALE;
  double dy = dt * sin(location.heading) * location.speed * LATITUDE_SCALE;
  location.longitude += dx;
  location.latitude += dy;
  return location;
}

double distance_between_locations(Location location1, Location location2) {
  double dx = (location2.longitude - location1.longitude) * cos(0.5 * (location1.latitude + location2.latitude));
  double dy = location2.latitude - location1.latitude;
  return sqrt(dx * dx + dy * dy) * EARTH_RADIUS;
}

void calculate_route(Location origin, Location destination) {
  printf("\nCalculating route from (%f, %f) to (%f, %f):\n", origin.latitude, origin.longitude,
                                                         destination.latitude, destination.longitude);
  double distance = distance_between_locations(origin, destination);
  printf("Distance: %f miles\n", distance);
  double heading = atan2(destination.latitude - origin.latitude, destination.longitude - origin.longitude);
  printf("Heading: %f degrees\n", heading);
  double travel_time = distance / origin.speed;
  printf("Travel time: %f hours\n", travel_time);
}

void simulate_gps_navigation(Location origin, Location destination, double dt) {
  Location current_location = origin;

  while (distance_between_locations(current_location, destination) > 0.1) {
    current_location = update_location(current_location, dt);
    printf("\nCurrent location: (%f, %f)\n", current_location.latitude, current_location.longitude);
  }

  printf("\nDestination reached!\n");
}

int main() {
  Location origin = create_location(37.7749, -122.4194, 0.0, 0.0);
  Location destination = create_location(37.7899, -122.4014, 0.0, 0.0);
  double dt = 1.0; // Time step in seconds

  calculate_route(origin, destination);
  simulate_gps_navigation(origin, destination, dt);

  return 0;
}