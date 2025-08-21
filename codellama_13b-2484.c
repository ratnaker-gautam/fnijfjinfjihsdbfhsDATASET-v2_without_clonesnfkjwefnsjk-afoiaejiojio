//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: multivariable
/* GPS Navigation Simulation Program */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.0
#define MILES_TO_KM 0.621371

// Structure to represent a point on the Earth's surface
typedef struct {
  double latitude;
  double longitude;
} Point;

// Structure to represent a GPS coordinate
typedef struct {
  double latitude;
  double longitude;
  double altitude;
} GPSCoord;

// Function to calculate the distance between two points on the Earth's surface
double distanceBetweenPoints(Point point1, Point point2) {
  double distance = acos(sin(point1.latitude * PI / 180.0) * sin(point2.latitude * PI / 180.0) + cos(point1.latitude * PI / 180.0) * cos(point2.latitude * PI / 180.0) * cos((point2.longitude - point1.longitude) * PI / 180.0)) * EARTH_RADIUS;
  return distance * MILES_TO_KM;
}

// Function to calculate the distance between two GPS coordinates
double distanceBetweenGPSCoords(GPSCoord coord1, GPSCoord coord2) {
  Point point1, point2;
  point1.latitude = coord1.latitude;
  point1.longitude = coord1.longitude;
  point2.latitude = coord2.latitude;
  point2.longitude = coord2.longitude;
  return distanceBetweenPoints(point1, point2);
}

// Function to calculate the distance between a GPS coordinate and a point on the Earth's surface
double distanceBetweenGPSCoordAndPoint(GPSCoord coord, Point point) {
  Point point2;
  point2.latitude = coord.latitude;
  point2.longitude = coord.longitude;
  return distanceBetweenPoints(point, point2);
}

// Main function
int main() {
  GPSCoord coord1, coord2, coord3;
  Point point1, point2, point3;

  coord1.latitude = 37.7749;
  coord1.longitude = -122.4194;
  coord2.latitude = 37.7785;
  coord2.longitude = -122.421;
  coord3.latitude = 37.7769;
  coord3.longitude = -122.4131;

  point1.latitude = 37.775;
  point1.longitude = -122.42;
  point2.latitude = 37.777;
  point2.longitude = -122.422;
  point3.latitude = 37.776;
  point3.longitude = -122.415;

  printf("Distance between GPS coordinates: %f\n", distanceBetweenGPSCoords(coord1, coord2));
  printf("Distance between GPS coordinate and point: %f\n", distanceBetweenGPSCoordAndPoint(coord1, point1));
  printf("Distance between points: %f\n", distanceBetweenPoints(point1, point2));

  return 0;
}