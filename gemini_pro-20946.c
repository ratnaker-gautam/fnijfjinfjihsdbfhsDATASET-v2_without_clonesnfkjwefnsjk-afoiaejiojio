//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_FLOORS 5
#define NUM_ELEVATORS 2

// Elevator states
#define IDLE 0
#define UP 1
#define DOWN 2

// Elevator data structure
typedef struct {
  int id;
  int state;
  int current_floor;
  int target_floor;
  pthread_mutex_t lock;
  pthread_cond_t cond;
} elevator_t;

// Passenger data structure
typedef struct {
  int id;
  int from_floor;
  int to_floor;
} passenger_t;

// Elevator queue
pthread_mutex_t elevator_queue_lock;
pthread_cond_t elevator_queue_cond;
passenger_t elevator_queue[NUM_FLOORS];
int elevator_queue_front = 0;
int elevator_queue_rear = 0;

// Elevator threads
pthread_t elevator_threads[NUM_ELEVATORS];

// Initialize elevators
void init_elevators(elevator_t *elevators) {
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    elevators[i].id = i;
    elevators[i].state = IDLE;
    elevators[i].current_floor = 0;
    elevators[i].target_floor = -1;
    pthread_mutex_init(&elevators[i].lock, NULL);
    pthread_cond_init(&elevators[i].cond, NULL);
  }
}

// Add passenger to elevator queue
void add_passenger_to_elevator_queue(passenger_t passenger) {
  pthread_mutex_lock(&elevator_queue_lock);
  elevator_queue[elevator_queue_rear] = passenger;
  elevator_queue_rear = (elevator_queue_rear + 1) % NUM_FLOORS;
  pthread_cond_signal(&elevator_queue_cond);
  pthread_mutex_unlock(&elevator_queue_lock);
}

// Remove passenger from elevator queue
passenger_t remove_passenger_from_elevator_queue() {
  pthread_mutex_lock(&elevator_queue_lock);
  passenger_t passenger = elevator_queue[elevator_queue_front];
  elevator_queue_front = (elevator_queue_front + 1) % NUM_FLOORS;
  pthread_mutex_unlock(&elevator_queue_lock);
  return passenger;
}

// Elevator thread function
void *elevator_thread(void *arg) {
  elevator_t *elevator = (elevator_t *)arg;

  while (1) {
    // Wait for a passenger to arrive
    pthread_mutex_lock(&elevator->lock);
    while (elevator->target_floor == -1) {
      pthread_cond_wait(&elevator->cond, &elevator->lock);
    }
    pthread_mutex_unlock(&elevator->lock);

    // Move the elevator to the target floor
    while (elevator->current_floor != elevator->target_floor) {
      if (elevator->current_floor < elevator->target_floor) {
        elevator->state = UP;
        elevator->current_floor++;
      } else {
        elevator->state = DOWN;
        elevator->current_floor--;
      }
      sleep(1);
    }

    // Open the elevator doors
    pthread_mutex_lock(&elevator->lock);
    elevator->state = IDLE;
    elevator->target_floor = -1;
    pthread_cond_signal(&elevator->cond);
    pthread_mutex_unlock(&elevator->lock);

    // Let the passengers off the elevator
    while (elevator->state == IDLE) {
      passenger_t passenger = remove_passenger_from_elevator_queue();
      if (passenger.id == -1) {
        break;
      }
      printf("Passenger %d exited the elevator on floor %d.\n", passenger.id, passenger.to_floor);
    }

    // Close the elevator doors
    pthread_mutex_lock(&elevator->lock);
    elevator->state = UP;
    pthread_cond_signal(&elevator->cond);
    pthread_mutex_unlock(&elevator->lock);
  }

  return NULL;
}

// Main function
int main() {
  // Initialize mutexes and condition variables
  pthread_mutex_init(&elevator_queue_lock, NULL);
  pthread_cond_init(&elevator_queue_cond, NULL);

  // Initialize elevators
  elevator_t elevators[NUM_ELEVATORS];
  init_elevators(elevators);

  // Create elevator threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
  }

  // Simulate passengers arriving and requesting elevators
  for (int i = 0; i < 10; i++) {
    int from_floor = rand() % NUM_FLOORS;
    int to_floor = rand() % NUM_FLOORS;
    passenger_t passenger = { .id = i, .from_floor = from_floor, .to_floor = to_floor };
    add_passenger_to_elevator_queue(passenger);
  }

  // Join elevator threads
  for (int i = 0; i < NUM_ELEVATORS; i++) {
    pthread_join(elevator_threads[i], NULL);
  }

  // Destroy mutexes and condition variables
  pthread_mutex_destroy(&elevator_queue_lock);
  pthread_cond_destroy(&elevator_queue_cond);

  return 0;
}