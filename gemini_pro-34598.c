//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

// Signal types
enum signal_type { RED, YELLOW, GREEN };

// Road types
enum road_type { NORTH_SOUTH, EAST_WEST };

// Traffic light states
enum state {
  GO,
  STOP,
  YELLOW_TO_RED,
  RED_TO_GREEN,
};

// Semaphore for controlling access to the shared data
sem_t mutex;

// Shared data
struct shared_data {
  enum signal_type north_south_signal;
  enum signal_type east_west_signal;
  enum state north_south_state;
  enum state east_west_state;
} shared_data;

// Function to initialize the traffic light system
void init_traffic_light_system() {
  // Initialize the semaphore
  sem_init(&mutex, 0, 1);

  // Initialize the shared data
  shared_data.north_south_signal = RED;
  shared_data.east_west_signal = GREEN;
  shared_data.north_south_state = STOP;
  shared_data.east_west_state = GO;
}

// Function to simulate the traffic light system
void simulate_traffic_light_system() {
  while (true) {
    // Acquire the semaphore
    sem_wait(&mutex);

    // Update the traffic light states
    switch (shared_data.north_south_state) {
      case GO:
        shared_data.north_south_signal = GREEN;
        shared_data.east_west_signal = RED;
        shared_data.north_south_state = YELLOW_TO_RED;
        shared_data.east_west_state = STOP;
        break;
      case STOP:
        shared_data.north_south_signal = RED;
        shared_data.east_west_signal = GREEN;
        shared_data.north_south_state = RED_TO_GREEN;
        shared_data.east_west_state = GO;
        break;
      case YELLOW_TO_RED:
        shared_data.north_south_signal = YELLOW;
        shared_data.north_south_state = STOP;
        break;
      case RED_TO_GREEN:
        shared_data.north_south_signal = GREEN;
        shared_data.north_south_state = GO;
        break;
    }

    switch (shared_data.east_west_state) {
      case GO:
        shared_data.east_west_signal = GREEN;
        shared_data.north_south_signal = RED;
        shared_data.east_west_state = YELLOW_TO_RED;
        shared_data.north_south_state = STOP;
        break;
      case STOP:
        shared_data.east_west_signal = RED;
        shared_data.north_south_signal = GREEN;
        shared_data.east_west_state = RED_TO_GREEN;
        shared_data.north_south_state = GO;
        break;
      case YELLOW_TO_RED:
        shared_data.east_west_signal = YELLOW;
        shared_data.east_west_state = STOP;
        break;
      case RED_TO_GREEN:
        shared_data.east_west_signal = GREEN;
        shared_data.east_west_state = GO;
        break;
    }

    // Release the semaphore
    sem_post(&mutex);

    // Sleep for 1 second
    sleep(1);
  }
}

// Main function
int main() {
  // Initialize the traffic light system
  init_traffic_light_system();

  // Simulate the traffic light system
  simulate_traffic_light_system();

  return 0;
}