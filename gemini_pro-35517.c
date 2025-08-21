//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

// Drone state
typedef enum {
  IDLE,
  FLYING,
  LANDED
} DroneState;

// Drone control commands
typedef enum {
  TAKEOFF,
  LAND,
  MOVE_FORWARD,
  MOVE_BACKWARD,
  MOVE_LEFT,
  MOVE_RIGHT,
  ROTATE_LEFT,
  ROTATE_RIGHT,
  STOP
} DroneCommand;

// Drone struct
typedef struct {
  DroneState state;
  int x;
  int y;
  int z;
  int yaw;
} Drone;

// Mutex for drone control
pthread_mutex_t drone_mutex = PTHREAD_MUTEX_INITIALIZER;

// Drone control function
void* drone_control(void* arg) {
  Drone* drone = (Drone*)arg;

  while (1) {
    // Wait for a command
    pthread_mutex_lock(&drone_mutex);
    DroneCommand command = getchar();
    pthread_mutex_unlock(&drone_mutex);

    // Execute the command
    switch (command) {
      case TAKEOFF:
        if (drone->state == IDLE) {
          drone->state = FLYING;
          printf("Drone taking off...\n");
        } else {
          printf("Drone is already flying.\n");
        }
        break;
      case LAND:
        if (drone->state == FLYING) {
          drone->state = LANDED;
          printf("Drone landing...\n");
        } else {
          printf("Drone is already landed.\n");
        }
        break;
      case MOVE_FORWARD:
        if (drone->state == FLYING) {
          drone->y++;
          printf("Drone moving forward...\n");
        } else {
          printf("Drone must be flying to move.\n");
        }
        break;
      case MOVE_BACKWARD:
        if (drone->state == FLYING) {
          drone->y--;
          printf("Drone moving backward...\n");
        } else {
          printf("Drone must be flying to move.\n");
        }
        break;
      case MOVE_LEFT:
        if (drone->state == FLYING) {
          drone->x--;
          printf("Drone moving left...\n");
        } else {
          printf("Drone must be flying to move.\n");
        }
        break;
      case MOVE_RIGHT:
        if (drone->state == FLYING) {
          drone->x++;
          printf("Drone moving right...\n");
        } else {
          printf("Drone must be flying to move.\n");
        }
        break;
      case ROTATE_LEFT:
        if (drone->state == FLYING) {
          drone->yaw--;
          printf("Drone rotating left...\n");
        } else {
          printf("Drone must be flying to rotate.\n");
        }
        break;
      case ROTATE_RIGHT:
        if (drone->state == FLYING) {
          drone->yaw++;
          printf("Drone rotating right...\n");
        } else {
          printf("Drone must be flying to rotate.\n");
        }
        break;
      case STOP:
        if (drone->state == FLYING) {
          drone->state = IDLE;
          printf("Drone stopped.\n");
        } else {
          printf("Drone is already stopped.\n");
        }
        break;
      default:
        printf("Invalid command.\n");
    }
  }

  return NULL;
}

int main() {
  // Create a drone
  Drone drone = {
    .state = IDLE,
    .x = 0,
    .y = 0,
    .z = 0,
    .yaw = 0
  };

  // Create a thread to control the drone
  pthread_t drone_control_thread;
  pthread_create(&drone_control_thread, NULL, drone_control, &drone);

  // Wait for the user to quit
  while (1) {
    if (getchar() == 'q') {
      break;
    }
  }

  // Stop the drone
  pthread_mutex_lock(&drone_mutex);
  drone.state = IDLE;
  pthread_mutex_unlock(&drone_mutex);

  // Join the drone control thread
  pthread_join(drone_control_thread, NULL);

  return 0;
}