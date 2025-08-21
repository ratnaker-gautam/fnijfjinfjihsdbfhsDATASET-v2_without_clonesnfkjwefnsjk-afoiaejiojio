//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: visionary
// Welcome to the Neon Navigator, the GPS of the future!

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

// Our advanced holographic map
typedef struct {
  char name[50];
  double latitude;
  double longitude;
} HolographicMap;

// Our fleet of autonomous vehicles
typedef struct {
  char model[50];
  int speed;
  char status[20];
} AutonomousVehicle;

// Our user interface
void displayMap(HolographicMap map[], int size) {
  printf("Neon Navigator Map:\n");
  for (int i = 0; i < size; i++) {
    printf("%s: (%.2f, %.2f)\n", map[i].name, map[i].latitude, map[i].longitude);
  }
}

void displayVehicleFleet(AutonomousVehicle vehicles[], int size) {
  printf("Neon Navigator Fleet:\n");
  for (int i = 0; i < size; i++) {
    printf("%s: %d km/h, %s\n", vehicles[i].model, vehicles[i].speed, vehicles[i].status);
  }
}

void simulateNavigation(HolographicMap map[], int mapSize, AutonomousVehicle vehicles[], int vehicleSize) {
  // Generate random destinations
  int destinations[vehicleSize];
  for (int i = 0; i < vehicleSize; i++) {
    destinations[i] = rand() % mapSize;
  }

  // Start navigation loop
  int time = 0;
  while (time < 100) {
    // Update vehicle locations
    for (int i = 0; i < vehicleSize; i++) {
      // Calculate distance to destination
      double distance = sqrt(pow(map[destinations[i]].latitude - map[vehicles[i].speed * time / 60].latitude, 2) +
                             pow(map[destinations[i]].longitude - map[vehicles[i].speed * time / 60].longitude, 2));

      // Update vehicle status
      if (distance < 0.1) {
        strcpy(vehicles[i].status, "Arrived");
      } else {
        strcpy(vehicles[i].status, "In transit");
      }
    }

    // Display updated information
    displayMap(map, mapSize);
    displayVehicleFleet(vehicles, vehicleSize);

    // Increment time
    time++;
  }
}

int main() {
  // Initialize our holographic map
  HolographicMap map[] = {
    {"City Center", 37.7749, -122.4194},
    {"Golden Gate Bridge", 37.8199, -122.4783},
    {"Alcatraz Island", 37.8266, -122.4229},
    {"Fisherman's Wharf", 37.8080, -122.4101},
    {"Presidio National Park", 37.7956, -122.4662}
  };

  // Initialize our fleet of autonomous vehicles
  AutonomousVehicle vehicles[] = {
    {"Tesla Model S", 100, "Idle"},
    {"Waymo One", 120, "Idle"},
    {"Zoox Robotaxi", 150, "Idle"}
  };

  // Welcome message
  srand(time(NULL));
  printf("Welcome to the Neon Navigator!\n");

  // Simulate navigation
  simulateNavigation(map, sizeof(map) / sizeof(map[0]), vehicles, sizeof(vehicles) / sizeof(vehicles[0]));

  return 0;
}