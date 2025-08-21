//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DRONES 100

// Structure to represent a drone
typedef struct drone {
  int id;
  float x;
  float y;
  float z;
  float vx;
  float vy;
  float vz;
  int armed;
} drone_t;

// Array of drones
drone_t drones[MAX_DRONES];

// Function to initialize the drones
void init_drones() {
  for (int i = 0; i < MAX_DRONES; i++) {
    drones[i].id = i;
    drones[i].x = 0.0f;
    drones[i].y = 0.0f;
    drones[i].z = 0.0f;
    drones[i].vx = 0.0f;
    drones[i].vy = 0.0f;
    drones[i].vz = 0.0f;
    drones[i].armed = 0;
  }
}

// Function to print the drones
void print_drones() {
  for (int i = 0; i < MAX_DRONES; i++) {
    printf("Drone %d: (%.2f, %.2f, %.2f)\n", drones[i].id, drones[i].x, drones[i].y, drones[i].z);
  }
}

// Function to update the drones' positions
void update_drones() {
  for (int i = 0; i < MAX_DRONES; i++) {
    if (drones[i].armed) {
      drones[i].x += drones[i].vx;
      drones[i].y += drones[i].vy;
      drones[i].z += drones[i].vz;
    }
  }
}

// Function to arm a drone
void arm_drone(int drone_id) {
  drones[drone_id].armed = 1;
}

// Function to disarm a drone
void disarm_drone(int drone_id) {
  drones[drone_id].armed = 0;
}

// Function to set a drone's velocity
void set_drone_velocity(int drone_id, float vx, float vy, float vz) {
  drones[drone_id].vx = vx;
  drones[drone_id].vy = vy;
  drones[drone_id].vz = vz;
}

// Function to get a drone's distance from the origin
float get_drone_distance(int drone_id) {
  return sqrtf(drones[drone_id].x * drones[drone_id].x + drones[drone_id].y * drones[drone_id].y + drones[drone_id].z * drones[drone_id].z);
}

// Main function
int main() {
  // Initialize the drones
  init_drones();

  // Print the drones
  print_drones();

  // Arm drone 0
  arm_drone(0);

  // Set drone 0's velocity
  set_drone_velocity(0, 1.0f, 2.0f, 3.0f);

  // Update the drones' positions
  update_drones();

  // Print the drones
  print_drones();

  // Get drone 0's distance from the origin
  float distance = get_drone_distance(0);

  // Print drone 0's distance from the origin
  printf("Drone 0's distance from the origin: %.2f\n", distance);

  return 0;
}