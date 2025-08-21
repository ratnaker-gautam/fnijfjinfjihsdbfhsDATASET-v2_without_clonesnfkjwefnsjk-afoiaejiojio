//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
  double latitude;
  double longitude;
  double altitude;
} Location;

typedef struct {
  Location currentLocation;
  Location destinationLocation;
  double speed;
  double heading;
} NavigationData;

void initializeNavigationData(NavigationData *navigationData) {
  navigationData->currentLocation.latitude = 0.0;
  navigationData->currentLocation.longitude = 0.0;
  navigationData->currentLocation.altitude = 0.0;
  navigationData->destinationLocation.latitude = 0.0;
  navigationData->destinationLocation.longitude = 0.0;
  navigationData->destinationLocation.altitude = 0.0;
  navigationData->speed = 0.0;
  navigationData->heading = 0.0;
}

void setDestinationLocation(NavigationData *navigationData, double latitude, double longitude, double altitude) {
  navigationData->destinationLocation.latitude = latitude;
  navigationData->destinationLocation.longitude = longitude;
  navigationData->destinationLocation.altitude = altitude;
}

void setSpeed(NavigationData *navigationData, double speed) {
  navigationData->speed = speed;
}

void setHeading(NavigationData *navigationData, double heading) {
  navigationData->heading = heading;
}

void updateCurrentLocation(NavigationData *navigationData) {
  double distance = navigationData->speed * 0.001;
  double bearing = navigationData->heading * PI / 180.0;
  double latitudeChange = distance * cos(bearing);
  double longitudeChange = distance * sin(bearing);
  navigationData->currentLocation.latitude += latitudeChange;
  navigationData->currentLocation.longitude += longitudeChange;
  navigationData->currentLocation.altitude += 0.0;
}

int main() {
  NavigationData navigationData;
  initializeNavigationData(&navigationData);
  setDestinationLocation(&navigationData, 40.7127, -74.0059, 0.0);
  setSpeed(&navigationData, 100.0);
  setHeading(&navigationData, 90.0);

  while (1) {
    updateCurrentLocation(&navigationData);
    printf("Current Location: %.6f, %.6f, %.6f\n", navigationData.currentLocation.latitude, navigationData.currentLocation.longitude, navigationData.currentLocation.altitude);
  }
  
  return 0;
}