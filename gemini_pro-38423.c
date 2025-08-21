//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible states of a bag
#define BAG_ARRIVING 0
#define BAG_WAITING 1
#define BAG_BEING_LOADED 2
#define BAG_LOADED 3

// Define the possible events that can occur
#define EVENT_BAG_ARRIVES 0
#define EVENT_BAG_LEAVES_QUEUE 1
#define EVENT_BAG_IS_LOADED 2

// Structure to represent a bag
typedef struct {
  int state;
  int arrival_time;
  int loading_time;
} bag;

// Structure to represent the airport baggage handling system
typedef struct {
  int num_bags;
  int num_waiting_bags;
  int num_loaded_bags;
  int current_time;
  bag *bags;
} baggage_system;

// Function to initialize the baggage system
void initialize_baggage_system(baggage_system *system, int num_bags) {
  system->num_bags = num_bags;
  system->num_waiting_bags = 0;
  system->num_loaded_bags = 0;
  system->current_time = 0;
  system->bags = malloc(sizeof(bag) * num_bags);
  for (int i = 0; i < num_bags; i++) {
    system->bags[i].state = BAG_ARRIVING;
    system->bags[i].arrival_time = rand() % 100;
    system->bags[i].loading_time = rand() % 10;
  }
}

// Function to simulate the baggage system
void simulate_baggage_system(baggage_system *system) {
  // Loop until all bags have been loaded
  while (system->num_loaded_bags < system->num_bags) {
    // Get the next event to occur
    int next_event = get_next_event(system);

    // Process the event
    switch (next_event) {
      case EVENT_BAG_ARRIVES:
        // A new bag has arrived
        arrive_bag(system);
        break;
      case EVENT_BAG_LEAVES_QUEUE:
        // A bag has left the waiting queue
        leave_queue(system);
        break;
      case EVENT_BAG_IS_LOADED:
        // A bag has been loaded onto the plane
        load_bag(system);
        break;
    }

    // Increment the current time
    system->current_time++;
  }
}

// Function to get the next event to occur
int get_next_event(baggage_system *system) {
  // Find the bag with the earliest arrival time
  int earliest_arrival_time = system->bags[0].arrival_time;
  int earliest_bag_index = 0;
  for (int i = 1; i < system->num_bags; i++) {
    if (system->bags[i].arrival_time < earliest_arrival_time) {
      earliest_arrival_time = system->bags[i].arrival_time;
      earliest_bag_index = i;
    }
  }

  // Find the bag with the earliest loading time
  int earliest_loading_time = system->bags[0].loading_time;
  int earliest_loading_bag_index = 0;
  for (int i = 1; i < system->num_bags; i++) {
    if (system->bags[i].loading_time < earliest_loading_time) {
      earliest_loading_time = system->bags[i].loading_time;
      earliest_loading_bag_index = i;
    }
  }

  // Determine which event occurs first
  int next_event;
  if (earliest_arrival_time < earliest_loading_time) {
    next_event = EVENT_BAG_ARRIVES;
  } else {
    next_event = EVENT_BAG_IS_LOADED;
  }

  return next_event;
}

// Function to arrive a bag
void arrive_bag(baggage_system *system) {
  // Find the first bag that has not yet arrived
  int first_unarrived_bag_index = -1;
  for (int i = 0; i < system->num_bags; i++) {
    if (system->bags[i].state == BAG_ARRIVING) {
      first_unarrived_bag_index = i;
      break;
    }
  }

  // If there are no more bags to arrive, return
  if (first_unarrived_bag_index == -1) {
    return;
  }

  // Set the bag's state to waiting
  system->bags[first_unarrived_bag_index].state = BAG_WAITING;

  // Increment the number of waiting bags
  system->num_waiting_bags++;
}

// Function to leave queue
void leave_queue(baggage_system *system) {
  // Find the first bag that is waiting
  int first_waiting_bag_index = -1;
  for (int i = 0; i < system->num_bags; i++) {
    if (system->bags[i].state == BAG_WAITING) {
      first_waiting_bag_index = i;
      break;
    }
  }

  // If there are no more bags waiting, return
  if (first_waiting_bag_index == -1) {
    return;
  }

  // Set the bag's state to being loaded
  system->bags[first_waiting_bag_index].state = BAG_BEING_LOADED;

  // Decrement the number of waiting bags
  system->num_waiting_bags--;
}

// Function to load bag
void load_bag(baggage_system *system) {
  // Find the first bag that is being loaded
  int first_being_loaded_bag_index = -1;
  for (int i = 0; i < system->num_bags; i++) {
    if (system->bags[i].state == BAG_BEING_LOADED) {
      first_being_loaded_bag_index = i;
      break;
    }
  }

  // If there are no more bags being loaded, return
  if (first_being_loaded_bag_index == -1) {
    return;
  }

  // Set the bag's state to loaded
  system->bags[first_being_loaded_bag_index].state = BAG_LOADED;

  // Increment the number of loaded bags
  system->num_loaded_bags++;
}

// Function to print the state of the baggage system
void print_baggage_system(baggage_system *system) {
  printf("Current time: %d\n", system->current_time);
  printf("Number of bags: %d\n", system->num_bags);
  printf("Number of waiting bags: %d\n", system->num_waiting_bags);
  printf("Number of loaded bags: %d\n", system->num_loaded_bags);
  for (int i = 0; i < system->num_bags; i++) {
    printf("Bag %d: state %d, arrival time %d, loading time %d\n", i, system->bags[i].state, system->bags[i].arrival_time,
           system->bags[i].loading_time);
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a baggage system
  baggage_system system;
  initialize_baggage_system(&system, 10);

  // Simulate the baggage system
  simulate_baggage_system(&system);

  // Print the state of the baggage system
  print_baggage_system(&system);

  return 0;
}