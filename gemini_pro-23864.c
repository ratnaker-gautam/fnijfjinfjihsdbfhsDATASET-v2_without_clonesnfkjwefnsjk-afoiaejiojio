//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Romeo and Juliet
//Prologue

//Heed my tale, fair youth and youthful fair,
//A tragic jest of love, a tale most rare.
//GPS our guide, through streets we roam,
//But fate awaits, where'er our path may roam.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//GPS Data Structures
typedef struct {
  float latitude;
  float longitude;
} Coordinate;

typedef struct {
  Coordinate start;
  Coordinate destination;
  float distance;
} Route;

//Function Declarations
Route calculateRoute(Coordinate start, Coordinate destination);
void printRoute(Route route);
void navigateRoute(Route route);

//Main
int main(int argc, char *argv[]) {
  //Random seed
  srand(time(NULL));
  
  //Characters Initialization
  Coordinate juliet = {45.560383, 9.280499};
  Coordinate romeo = {45.443809, 12.346486};

  //Romeo's Path
  printf("Romeo's Journey\n\n");
  Route romeosRoute = calculateRoute(romeo, juliet);
  printRoute(romeosRoute);

  //Juliet's Path
  printf("\nJuliet's Journey\n\n");
  Route julietsRoute = calculateRoute(juliet, romeo);
  printRoute(julietsRoute);

  //The Meeting
  printf("\nThe Meeting Point\n\n");
  navigateRoute(romeosRoute);
  navigateRoute(julietsRoute);

  return 0;
}

//Calculating the Route
Route calculateRoute(Coordinate start, Coordinate destination) {
  //Random Distance Calculation
  float distance = (float) rand() / RAND_MAX * 100.0;
  
  Route route = {
    .start = start,
    .destination = destination,
    .distance = distance
  };

  return route;
}

//Printing the Route
void printRoute(Route route) {
  printf("Start Latitude: %f\n", route.start.latitude);
  printf("Start Longitude: %f\n", route.start.longitude);
  printf("Destination Latitude: %f\n", route.destination.latitude);
  printf("Destination Longitude: %f\n", route.destination.longitude);
  printf("Distance: %.2f km\n", route.distance);
}

//Navigating the Route
void navigateRoute(Route route) {
  //Fancy Navigating Logic
  printf("Starting from (%f, %f)\n", route.start.latitude, route.start.longitude);

  //Random Coordinates Interpolation
  for (int i = 0; i < 10; i++) {
    float interpolatedLat = route.start.latitude + (route.destination.latitude - route.start.latitude) * (i / 10.0);
    float interpolatedLon = route.start.longitude + (route.destination.longitude - route.start.longitude) * (i / 10.0);
    printf("Navigating to (%f, %f)\n", interpolatedLat, interpolatedLon);
  }

  printf("Arrived at (%f, %f)\n\n", route.destination.latitude, route.destination.longitude);
}