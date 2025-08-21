//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOCATIONS 100
#define MAX_GPS_DATA 100

typedef struct {
  char location[20];
  double latitude;
  double longitude;
} Location;

Location locations[MAX_LOCATIONS];
int num_locations = 0;

void add_location(char* location, double latitude, double longitude) {
  if (num_locations >= MAX_LOCATIONS) {
    printf("Maximum number of locations reached.\n");
    return;
  }

  strcpy(locations[num_locations].location, location);
  locations[num_locations].latitude = latitude;
  locations[num_locations].longitude = longitude;
  num_locations++;
}

void navigate(double latitude, double longitude) {
  int i;
  for (i = 0; i < num_locations; i++) {
    double distance = sqrt((latitude - locations[i].latitude) * (latitude - locations[i].latitude) + (longitude - locations[i].longitude) * (longitude - locations[i].longitude));
    if (distance < 0.01) {
      printf("You have arrived at %s.\n", locations[i].location);
      break;
    }
  }
}

int main() {
  add_location("New York", 40.7128, -74.0060);
  add_location("Los Angeles", 34.0522, -118.2437);
  add_location("Chicago", 41.8781, -87.6298);
  add_location("Houston", 29.7604, -95.3698);
  add_location("Phoenix", 33.4484, -112.0740);
  add_location("Philadelphia", 39.9526, -75.1652);
  add_location("San Antonio", 29.4241, -98.4936);
  add_location("San Diego", 32.7157, -117.1611);
  add_location("Dallas", 32.7766, -96.7969);
  add_location("San Jose", 37.3382, -121.8863);

  srand(time(NULL));
  double latitude = rand() % 90 - 45;
  double longitude = rand() % 180 - 90;

  navigate(latitude, longitude);

  return 0;
}