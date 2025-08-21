//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdatomic.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 5

typedef struct {
  int floor;
  int dest;
} elevator_request;

// Mutex to protect the elevator request queue
pthread_mutex_t request_queue_mutex = PTHREAD_MUTEX_INITIALIZER;
// Condition variable to signal when there is a new request in the queue
pthread_cond_t request_queue_cond = PTHREAD_COND_INITIALIZER;
// Queue of elevator requests
elevator_request request_queue[MAX_PASSENGERS];
// Head and tail indices of the request queue
int request_queue_head = 0;
int request_queue_tail = 0;
// Flag to indicate whether the simulation is running
_Atomic int running = 1;

// Thread function for each elevator
void *elevator_thread(void *arg) {
  int elevator_id = (int)arg;
  int current_floor = 0;
  while (running) {
    // Check if there are any pending requests
    pthread_mutex_lock(&request_queue_mutex);
    while (request_queue_head == request_queue_tail) {
      // Wait for a new request
      pthread_cond_wait(&request_queue_cond, &request_queue_mutex);
    }
    // Get the next request from the queue
    elevator_request request = request_queue[request_queue_head];
    request_queue_head = (request_queue_head + 1) % MAX_PASSENGERS;
    pthread_mutex_unlock(&request_queue_mutex);

    // Move the elevator to the requested floor
    while (current_floor != request.floor) {
      if (current_floor < request.floor) {
        current_floor++;
      } else {
        current_floor--;
      }
      printf("Elevator %d is moving to floor %d\n", elevator_id, current_floor);
      sleep(1);
    }

    // Open the doors and let the passenger in
    printf("Elevator %d is opening doors at floor %d\n", elevator_id, current_floor);
    sleep(1);

    // Move the elevator to the destination floor
    while (current_floor != request.dest) {
      if (current_floor < request.dest) {
        current_floor++;
      } else {
        current_floor--;
      }
      printf("Elevator %d is moving to floor %d\n", elevator_id, current_floor);
      sleep(1);
    }

    // Open the doors and let the passenger out
    printf("Elevator %d is opening doors at floor %d\n", elevator_id, current_floor);
    sleep(1);
  }
  return NULL;
}

// Thread function for the passenger input thread
void *passenger_input_thread(void *arg) {
  while (running) {
    int floor, dest;
    printf("Enter your current floor: ");
    scanf("%d", &floor);
    printf("Enter your destination floor: ");
    scanf("%d", &dest);

    // Add the request to the queue
    pthread_mutex_lock(&request_queue_mutex);
    request_queue[request_queue_tail].floor = floor;
    request_queue[request_queue_tail].dest = dest;
    request_queue_tail = (request_queue_tail + 1) % MAX_PASSENGERS;
    pthread_cond_signal(&request_queue_cond);
    pthread_mutex_unlock(&request_queue_mutex);
  }
  return NULL;
}

int main() {
  // Create the elevator threads
  pthread_t elevator_threads[NUM_ELEVATORS];
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, (void *)i);
  }

  // Create the passenger input thread
  pthread_t passenger_input_thread;
  pthread_create(&passenger_input_thread, NULL, passenger_input_thread, NULL);

  // Wait for the input thread to finish
  pthread_join(passenger_input_thread, NULL);

  // Stop the elevators
  running = 0;

  // Join the elevator threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  return 0;
}