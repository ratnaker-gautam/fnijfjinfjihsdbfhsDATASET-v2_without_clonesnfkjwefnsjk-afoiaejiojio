//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bags that can be handled at a time
#define MAX_BAGS 100

// Define the types of events that can occur
typedef enum {
  ARRIVAL,
  DEPARTURE,
  TRANSFER
} event_type;

// Define the structure of an event
typedef struct {
  event_type type;
  int bag_id;
  int flight_id;
  int arrival_time;
  int departure_time;
} event;

// Define the structure of the baggage handling system
typedef struct {
  event queue[MAX_BAGS];
  int head;
  int tail;
} baggage_handling_system;

// Initialize the baggage handling system
void init_baggage_handling_system(baggage_handling_system *system) {
  system->head = 0;
  system->tail = 0;
}

// Add an event to the queue
void add_event(baggage_handling_system *system, event *event) {
  system->queue[system->tail] = *event;
  system->tail = (system->tail + 1) % MAX_BAGS;
}

// Get the next event from the queue
event *get_next_event(baggage_handling_system *system) {
  if (system->head == system->tail) {
    return NULL;
  }
  event *event = &system->queue[system->head];
  system->head = (system->head + 1) % MAX_BAGS;
  return event;
}

// Simulate the baggage handling system
void simulate_baggage_handling_system(baggage_handling_system *system) {
  while (1) {
    // Get the next event from the queue
    event *event = get_next_event(system);
    if (event == NULL) {
      break;
    }

    // Process the event
    switch (event->type) {
      case ARRIVAL:
        printf("Bag %d arrived on flight %d at time %d\n", event->bag_id, event->flight_id, event->arrival_time);
        break;
      case DEPARTURE:
        printf("Bag %d departed on flight %d at time %d\n", event->bag_id, event->flight_id, event->departure_time);
        break;
      case TRANSFER:
        printf("Bag %d transferred from flight %d to flight %d at time %d\n", event->bag_id, event->flight_id, event->departure_time, event->arrival_time);
        break;
    }
  }
}

// Generate a random event
event generate_random_event() {
  event event;
  event.type = rand() % 3;
  event.bag_id = rand() % 1000;
  event.flight_id = rand() % 100;
  event.arrival_time = rand() % 1000;
  event.departure_time = rand() % 1000;
  return event;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the baggage handling system
  baggage_handling_system system;
  init_baggage_handling_system(&system);

  // Generate 100 random events
  for (int i = 0; i < 100; i++) {
    event event = generate_random_event();
    add_event(&system, &event);
  }

  // Simulate the baggage handling system
  simulate_baggage_handling_system(&system);

  return 0;
}