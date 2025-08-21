//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the road and traffic light states
#define ROAD_LENGTH 100
#define RED 0
#define GREEN 1

// Define the car types
#define CAR_NORMAL 0
#define CAR_POLICE 1
#define CAR_AMBULANCE 2

// Define the car colors
#define COLOR_RED "\033[0;31m"
#define COLOR_GREEN "\033[0;32m"
#define COLOR_YELLOW "\033[0;33m"
#define COLOR_BLUE "\033[0;34m"
#define COLOR_MAGENTA "\033[0;35m"
#define COLOR_CYAN "\033[0;36m"
#define COLOR_WHITE "\033[0;37m"

// Define the car speeds
#define SPEED_NORMAL 1
#define SPEED_POLICE 2
#define SPEED_AMBULANCE 3

// Define the probability of each car type appearing
#define PROBABILITY_NORMAL 0.8
#define PROBABILITY_POLICE 0.1
#define PROBABILITY_AMBULANCE 0.1

// Define the traffic light states
#define TL_RED "\033[0;31m[RED]\033[0;37m"
#define TL_GREEN "\033[0;32m[GREEN]\033[0;37m"

// Create a struct to represent a car
typedef struct car {
  int type;
  int speed;
  int position;
  char *color;
} car;

// Create a struct to represent the road
typedef struct road {
  car *cars[ROAD_LENGTH];
  int traffic_light;
} road;

// Create a function to initialize the road
void init_road(road *r) {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    r->cars[i] = NULL;
  }
  r->traffic_light = GREEN;
}

// Create a function to generate a random car
car *generate_car() {
  car *c = malloc(sizeof(car));
  c->type = rand() % 3;
  c->speed = (c->type == CAR_NORMAL) ? SPEED_NORMAL : (c->type == CAR_POLICE) ? SPEED_POLICE : SPEED_AMBULANCE;
  c->position = 0;
  switch (c->type) {
    case CAR_NORMAL:
      c->color = COLOR_RED;
      break;
    case CAR_POLICE:
      c->color = COLOR_BLUE;
      break;
    case CAR_AMBULANCE:
      c->color = COLOR_YELLOW;
      break;
  }
  return c;
}

// Create a function to add a car to the road
void add_car(road *r, car *c) {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    if (r->cars[i] == NULL) {
      r->cars[i] = c;
      break;
    }
  }
}

// Create a function to move the cars on the road
void move_cars(road *r) {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    if (r->cars[i] != NULL) {
      r->cars[i]->position += r->cars[i]->speed;
      if (r->cars[i]->position >= ROAD_LENGTH) {
        r->cars[i] = NULL;
      }
    }
  }
}

// Create a function to update the traffic light
void update_traffic_light(road *r) {
  if (r->traffic_light == RED) {
    r->traffic_light = GREEN;
  } else {
    r->traffic_light = RED;
  }
}

// Create a function to draw the road
void draw_road(road *r) {
  printf("\n");
  for (int i = 0; i < ROAD_LENGTH; i++) {
    if (r->cars[i] != NULL) {
      printf("%s", r->cars[i]->color);
    } else {
      printf(" ");
    }
  }
  printf("\n");
  printf("Traffic light: %s\n", (r->traffic_light == RED) ? TL_RED : TL_GREEN);
}

// Create a function to run the traffic simulation
void run_simulation(road *r) {
  while (1) {
    // Generate a new car
    if (rand() % 100 < 80) {
      car *c = generate_car();
      add_car(r, c);
    }

    // Move the cars
    move_cars(r);

    // Update the traffic light
    update_traffic_light(r);

    // Draw the road
    draw_road(r);

    // Sleep for a bit
    usleep(100000);
  }
}

// Create a main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Create a road
  road r;
  init_road(&r);

  // Run the traffic simulation
  run_simulation(&r);

  return 0;
}