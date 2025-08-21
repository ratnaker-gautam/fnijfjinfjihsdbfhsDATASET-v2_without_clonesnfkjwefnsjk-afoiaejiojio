//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
  double lat;
  double lon;
} Coordinate;

typedef struct {
  Coordinate current;
  Coordinate destination;
  double speed;
} Car;

void initCar(Car *car, double lat, double lon, double speed) {
  car->current.lat = lat;
  car->current.lon = lon;
  car->destination.lat = lat;
  car->destination.lon = lon;
  car->speed = speed;
}

void updateCar(Car *car) {
  double dx = car->destination.lat - car->current.lat;
  double dy = car->destination.lon - car->current.lon;
  double distance = sqrt(dx * dx + dy * dy);
  double dt = distance / car->speed;

  car->current.lat += dx / dt;
  car->current.lon += dy / dt;
}

void printCar(Car *car) {
  printf("Current: (%f, %f)\n", car->current.lat, car->current.lon);
  printf("Destination: (%f, %f)\n", car->destination.lat, car->destination.lon);
  printf("Speed: %f\n", car->speed);
}

int main() {
  Car car;
  initCar(&car, 37.7749, 122.4194, 50);

  while (1) {
    updateCar(&car);
    printCar(&car);
    sleep(1);
  }

  return 0;
}