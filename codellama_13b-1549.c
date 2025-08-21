//Code Llama-13B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
 
#define VEHICLE_COUNT 10
#define MAX_SPEED 100
#define MIN_SPEED 50
#define MAX_ACCEL 20
#define MIN_ACCEL 10
#define MAX_BRAKE 20
#define MIN_BRAKE 10
 
typedef struct vehicle {
  int id;
  int speed;
  int accel;
  int brake;
} vehicle_t;
 
void generate_vehicles(vehicle_t *vehicles) {
  int i;
  for (i = 0; i < VEHICLE_COUNT; i++) {
    vehicles[i].id = i;
    vehicles[i].speed = (rand() % (MAX_SPEED - MIN_SPEED + 1)) + MIN_SPEED;
    vehicles[i].accel = (rand() % (MAX_ACCEL - MIN_ACCEL + 1)) + MIN_ACCEL;
    vehicles[i].brake = (rand() % (MAX_BRAKE - MIN_BRAKE + 1)) + MIN_BRAKE;
  }
}
 
void simulate_vehicles(vehicle_t *vehicles, int num_vehicles) {
  int i, j;
  for (i = 0; i < num_vehicles; i++) {
    printf("Vehicle %d: speed = %d, accel = %d, brake = %d\n", vehicles[i].id, vehicles[i].speed, vehicles[i].accel, vehicles[i].brake);
    for (j = 0; j < vehicles[i].speed; j++) {
      if (rand() % 2 == 0) {
        vehicles[i].speed += vehicles[i].accel;
        printf("Vehicle %d: speed increased to %d\n", vehicles[i].id, vehicles[i].speed);
      } else {
        vehicles[i].speed -= vehicles[i].brake;
        printf("Vehicle %d: speed decreased to %d\n", vehicles[i].id, vehicles[i].speed);
      }
    }
  }
}
 
int main() {
  srand(time(NULL));
  vehicle_t vehicles[VEHICLE_COUNT];
  generate_vehicles(vehicles);
  simulate_vehicles(vehicles, VEHICLE_COUNT);
  return 0;
}