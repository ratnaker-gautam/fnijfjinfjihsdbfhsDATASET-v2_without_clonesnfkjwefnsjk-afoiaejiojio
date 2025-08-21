//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the haunted house
#define ROOMS 10
#define MAX_PEOPLE 50

// Define the possible events
#define EVENT_NONE 0
#define EVENT_SCREAM 1
#define EVENT_DOOR_CREAK 2
#define EVENT_FOOTSTEPS 3
#define EVENT_GHOST 4

// Define the thread data
typedef struct {
  int id;
  int room;
  int event;
} thread_data_t;

// Create a mutex to protect the shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Create a condition variable to signal when an event occurs
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Create an array of thread data
thread_data_t threads[MAX_PEOPLE];

// Create an array of rooms
int rooms[ROOMS];

// Function to generate a random event
int generate_event() {
  int event = rand() % 5;
  return event;
}

// Function to handle an event
void handle_event(int event) {
  switch (event) {
    case EVENT_SCREAM:
      printf("A scream echoes through the house.\n");
      break;
    case EVENT_DOOR_CREAK:
      printf("A door creaks open.\n");
      break;
    case EVENT_FOOTSTEPS:
      printf("Footsteps can be heard approaching.\n");
      break;
    case EVENT_GHOST:
      printf("A ghost appears!\n");
      break;
    default:
      break;
  }
}

// Function to run by each thread
void *thread_function(void *arg) {
  thread_data_t *data = (thread_data_t *)arg;

  // Loop forever
  while (1) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait for an event to occur
    pthread_cond_wait(&cond, &mutex);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Handle the event
    handle_event(data->event);
  }

  return NULL;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the threads
  for (int i = 0; i < MAX_PEOPLE; i++) {
    threads[i].id = i;
    threads[i].room = rand() % ROOMS;
    threads[i].event = EVENT_NONE;

    pthread_t thread;
    pthread_create(&thread, NULL, thread_function, (void *)&threads[i]);
  }

  // Loop forever
  while (1) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Generate a random event
    int event = generate_event();

    // Update the shared data
    for (int i = 0; i < MAX_PEOPLE; i++) {
      if (threads[i].room == event) {
        threads[i].event = event;
      }
    }

    // Signal that an event has occurred
    pthread_cond_broadcast(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Sleep for a bit
    sleep(1);
  }

  return 0;
}