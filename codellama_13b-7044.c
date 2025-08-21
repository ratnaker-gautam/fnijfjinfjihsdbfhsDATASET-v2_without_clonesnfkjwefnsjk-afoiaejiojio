//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: thoughtful
// Airport Baggage Handling Simulation

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Constants
#define TOTAL_PASSENGERS 100
#define MAX_BAGGAGE_PER_PASSENGER 3
#define MAX_BAGGAGE_WEIGHT 50
#define MIN_BAGGAGE_WEIGHT 10
#define MAX_BAGGAGE_DELAY 10
#define MIN_BAGGAGE_DELAY 5
#define MIN_BAGGAGE_HANDLING_TIME 5
#define MAX_BAGGAGE_HANDLING_TIME 10

// Types
typedef struct {
  int weight;
  int delay;
} Baggage;

typedef struct {
  int id;
  int baggage_count;
  Baggage baggage[MAX_BAGGAGE_PER_PASSENGER];
} Passenger;

// Functions
void print_baggage(Baggage b) {
  printf("Baggage: %d kg, %d minutes delay\n", b.weight, b.delay);
}

void print_passenger(Passenger p) {
  printf("Passenger %d:\n", p.id);
  for (int i = 0; i < p.baggage_count; i++) {
    print_baggage(p.baggage[i]);
  }
  printf("\n");
}

int main() {
  Passenger passengers[TOTAL_PASSENGERS];

  // Initialize passengers
  for (int i = 0; i < TOTAL_PASSENGERS; i++) {
    passengers[i].id = i + 1;
    passengers[i].baggage_count = rand() % (MAX_BAGGAGE_PER_PASSENGER + 1);
    for (int j = 0; j < passengers[i].baggage_count; j++) {
      passengers[i].baggage[j].weight = rand() % (MAX_BAGGAGE_WEIGHT + 1 - MIN_BAGGAGE_WEIGHT) + MIN_BAGGAGE_WEIGHT;
      passengers[i].baggage[j].delay = rand() % (MAX_BAGGAGE_DELAY + 1 - MIN_BAGGAGE_DELAY) + MIN_BAGGAGE_DELAY;
    }
  }

  // Sort passengers by baggage weight
  for (int i = 0; i < TOTAL_PASSENGERS - 1; i++) {
    for (int j = i + 1; j < TOTAL_PASSENGERS; j++) {
      if (passengers[i].baggage[0].weight > passengers[j].baggage[0].weight) {
        Passenger temp = passengers[i];
        passengers[i] = passengers[j];
        passengers[j] = temp;
      }
    }
  }

  // Print passengers
  for (int i = 0; i < TOTAL_PASSENGERS; i++) {
    print_passenger(passengers[i]);
  }

  // Simulate baggage handling
  for (int i = 0; i < TOTAL_PASSENGERS; i++) {
    for (int j = 0; j < passengers[i].baggage_count; j++) {
      int handling_time = rand() % (MAX_BAGGAGE_HANDLING_TIME + 1 - MIN_BAGGAGE_HANDLING_TIME) + MIN_BAGGAGE_HANDLING_TIME;
      sleep(handling_time);
      printf("Handling baggage for %d minutes\n", handling_time);
    }
  }

  return 0;
}