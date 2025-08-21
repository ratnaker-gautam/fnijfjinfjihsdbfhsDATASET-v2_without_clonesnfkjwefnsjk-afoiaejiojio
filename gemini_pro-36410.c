//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Romeo and Juliet traffic simulation

// The city is represented as a 2D array of cells. Each cell can be either empty, occupied by a car, or occupied by a traffic light.
char city[100][100];

// The cars are represented as structures. Each car has an x and y coordinate, and a direction (north, south, east, or west).
struct car {
  int x;
  int y;
  int direction;
};

// The traffic lights are represented as structures. Each traffic light has an x and y coordinate, and a state (green, yellow, or red).
struct traffic_light {
  int x;
  int y;
  int state;
};

// Initialize the city.
void init_city() {
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      city[i][j] = ' ';
    }
  }
}

// Create a new car.
struct car *create_car(int x, int y, int direction) {
  struct car *car = malloc(sizeof(struct car));
  car->x = x;
  car->y = y;
  car->direction = direction;
  return car;
}

// Create a new traffic light.
struct traffic_light *create_traffic_light(int x, int y, int state) {
  struct traffic_light *traffic_light = malloc(sizeof(struct traffic_light));
  traffic_light->x = x;
  traffic_light->y = y;
  traffic_light->state = state;
  return traffic_light;
}

// Move a car.
void move_car(struct car *car) {
  switch (car->direction) {
    case 0: // North
      car->y--;
      break;
    case 1: // South
      car->y++;
      break;
    case 2: // East
      car->x++;
      break;
    case 3: // West
      car->x--;
      break;
  }
}

// Update the traffic lights.
void update_traffic_lights() {
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      if (city[i][j] == 'T') {
        struct traffic_light *traffic_light = (struct traffic_light *)city[i][j];
        switch (traffic_light->state) {
          case 0: // Green
            traffic_light->state = 1; // Yellow
            break;
          case 1: // Yellow
            traffic_light->state = 2; // Red
            break;
          case 2: // Red
            traffic_light->state = 0; // Green
            break;
        }
      }
    }
  }
}

// Draw the city.
void draw_city() {
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      printf("%c", city[i][j]);
    }
    printf("\n");
  }
}

// Main function.
int main() {
  // Initialize the city.
  init_city();

  // Create some cars.
  struct car *car1 = create_car(0, 0, 0);
  struct car *car2 = create_car(0, 1, 1);
  struct car *car3 = create_car(0, 2, 2);
  struct car *car4 = create_car(0, 3, 3);

  // Create some traffic lights.
  struct traffic_light *traffic_light1 = create_traffic_light(0, 0, 0);
  struct traffic_light *traffic_light2 = create_traffic_light(0, 1, 1);
  struct traffic_light *traffic_light3 = create_traffic_light(0, 2, 2);
  struct traffic_light *traffic_light4 = create_traffic_light(0, 3, 3);

  // Place the cars and traffic lights in the city.
  city[car1->x][car1->y] = 'C';
  city[car2->x][car2->y] = 'C';
  city[car3->x][car3->y] = 'C';
  city[car4->x][car4->y] = 'C';
  city[traffic_light1->x][traffic_light1->y] = 'T';
  city[traffic_light2->x][traffic_light2->y] = 'T';
  city[traffic_light3->x][traffic_light3->y] = 'T';
  city[traffic_light4->x][traffic_light4->y] = 'T';

  // Draw the city.
  draw_city();

  // Main loop.
  while (1) {
    // Move the cars.
    move_car(car1);
    move_car(car2);
    move_car(car3);
    move_car(car4);

    // Update the traffic lights.
    update_traffic_lights();

    // Draw the city.
    draw_city();

    // Sleep for a while.
    usleep(100000);
  }

  return 0;
}