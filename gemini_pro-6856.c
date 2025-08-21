//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: artistic
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24

struct Point {
  int x;
  int y;
};

struct Destination {
  char *name;
  struct Point point;
};

struct Car {
  struct Point point;
  float speed;
};

// Create a new point
struct Point createPoint(int x, int y) {
  struct Point point;
  point.x = x;
  point.y = y;
  return point;
}

// Create a new destination
struct Destination createDestination(char *name, struct Point point) {
  struct Destination destination;
  destination.name = name;
  destination.point = point;
  return destination;
}

// Create a new car
struct Car createCar(struct Point point, float speed) {
  struct Car car;
  car.point = point;
  car.speed = speed;
  return car;
}

// Draw the map
void drawMap(char map[HEIGHT][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }
}

// Update the car's position
void updateCarPosition(struct Car *car, struct Destination *destination) {
  float dx = destination->point.x - car->point.x;
  float dy = destination->point.y - car->point.y;
  float distance = sqrt(dx * dx + dy * dy);
  float time = distance / car->speed;
  car->point.x += dx * time / distance;
  car->point.y += dy * time / distance;
}

// Main function
int main() {
  // Create the map
  char map[HEIGHT][WIDTH];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      map[i][j] = ' ';
    }
  }

  // Create the destinations
  struct Destination destinations[] = {
    createDestination("Home", createPoint(10, 10)),
    createDestination("Work", createPoint(70, 10)),
    createDestination("Store", createPoint(40, 20)),
  };

  // Create the car
  struct Car car = createCar(createPoint(10, 10), 10);

  // Main loop
  while (1) {
    // Update the car's position
    updateCarPosition(&car, &destinations[rand() % 3]);

    // Draw the map
    drawMap(map);

    // Sleep for a bit
    usleep(100000);
  }

  return 0;
}