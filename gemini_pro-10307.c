//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the airport's baggage handling system
#define BAGGAGE_HANDLING_SYSTEM_SIZE 100
int baggage_handling_system[BAGGAGE_HANDLING_SYSTEM_SIZE];

// Define the types of baggage
#define BAGGAGE_TYPE_REGULAR 0
#define BAGGAGE_TYPE_OVERWEIGHT 1
#define BAGGAGE_TYPE_FRAGILE 2

// Define the status of baggage
#define BAGGAGE_STATUS_IN_TRANSIT 0
#define BAGGAGE_STATUS_DELIVERED 1
#define BAGGAGE_STATUS_LOST 2

// Define the types of events
#define EVENT_TYPE_ARRIVAL 0
#define EVENT_TYPE_DEPARTURE 1
#define EVENT_TYPE_LOST 2

// Define the event structure
typedef struct {
  int type;
  int baggage_id;
  int time;
} event;

// Define the event queue
#define EVENT_QUEUE_SIZE 100
event event_queue[EVENT_QUEUE_SIZE];

// Initialize the airport's baggage handling system
void initialize_baggage_handling_system() {
  for (int i = 0; i < BAGGAGE_HANDLING_SYSTEM_SIZE; i++) {
    baggage_handling_system[i] = -1;
  }
}

// Generate a random baggage event
event generate_random_baggage_event() {
  event event;
  event.type = rand() % 3;
  event.baggage_id = rand() % 100;
  event.time = rand() % 100;
  return event;
}

// Process a baggage event
void process_baggage_event(event event) {
  switch (event.type) {
    case EVENT_TYPE_ARRIVAL:
      // If the baggage handling system is full, the baggage is lost
      if (baggage_handling_system[event.baggage_id] != -1) {
        baggage_handling_system[event.baggage_id] = BAGGAGE_STATUS_LOST;
        printf("Oh no! Baggage %d has been lost!\n", event.baggage_id);
        return;
      }

      // Otherwise, the baggage is placed in the baggage handling system
      baggage_handling_system[event.baggage_id] = BAGGAGE_STATUS_IN_TRANSIT;
      printf("Baggage %d has arrived.\n", event.baggage_id);
      break;

    case EVENT_TYPE_DEPARTURE:
      // If the baggage is not in the baggage handling system, it is lost
      if (baggage_handling_system[event.baggage_id] == -1) {
        baggage_handling_system[event.baggage_id] = BAGGAGE_STATUS_LOST;
        printf("Oh no! Baggage %d has been lost!\n", event.baggage_id);
        return;
      }

      // Otherwise, the baggage is removed from the baggage handling system
      baggage_handling_system[event.baggage_id] = BAGGAGE_STATUS_DELIVERED;
      printf("Baggage %d has departed.\n", event.baggage_id);
      break;

    case EVENT_TYPE_LOST:
      // The baggage is lost
      baggage_handling_system[event.baggage_id] = BAGGAGE_STATUS_LOST;
      printf("Oh no! Baggage %d has been lost!\n", event.baggage_id);
      break;
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the airport's baggage handling system
  initialize_baggage_handling_system();

  // Generate a random sequence of baggage events
  for (int i = 0; i < 100; i++) {
    event event = generate_random_baggage_event();
    event_queue[i] = event;
  }

  // Process the baggage events
  for (int i = 0; i < 100; i++) {
    event event = event_queue[i];
    process_baggage_event(event);
  }

  return 0;
}