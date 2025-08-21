//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define DRONE_COUNT 5

typedef struct drone {
  int id;
  int x;
  int y;
  int z;
  int yaw;
  int pitch;
  int roll;
} drone_t;

drone_t drones[DRONE_COUNT];

pthread_t drone_threads[DRONE_COUNT];

void *drone_control(void *arg) {
  drone_t *drone = (drone_t *)arg;

  while (1) {
    // Read control inputs for the drone
    int throttle, yaw, pitch, roll;
    scanf("%d %d %d %d", &throttle, &yaw, &pitch, &roll);

    // Update the drone's state
    drone->x += throttle * cos(yaw) * cos(pitch);
    drone->y += throttle * sin(yaw) * cos(pitch);
    drone->z += throttle * sin(pitch);
    drone->yaw += yaw;
    drone->pitch += pitch;
    drone->roll += roll;

    // Send the updated state to the drone
    printf("Sending state to drone %d: x=%d, y=%d, z=%d, yaw=%d, pitch=%d, roll=%d\n", drone->id, drone->x, drone->y, drone->z, drone->yaw, drone->pitch, drone->roll);
  }

  return NULL;
}

int main() {
  // Initialize the drones
  for (int i = 0; i < DRONE_COUNT; i++) {
    drones[i].id = i;
    drones[i].x = 0;
    drones[i].y = 0;
    drones[i].z = 0;
    drones[i].yaw = 0;
    drones[i].pitch = 0;
    drones[i].roll = 0;
  }

  // Create the drone control threads
  for (int i = 0; i < DRONE_COUNT; i++) {
    pthread_create(&drone_threads[i], NULL, drone_control, &drones[i]);
  }

  // Wait for the drone control threads to finish
  for (int i = 0; i < DRONE_COUNT; i++) {
    pthread_join(drone_threads[i], NULL);
  }

  return 0;
}