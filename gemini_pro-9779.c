//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10

struct bag {
  int id;
  int flight;
  int weight;
};

struct flight {
  int id;
  int destination;
  int capacity;
  int bags_loaded;
  struct bag bags[MAX_BAGS];
};

struct airport {
  struct flight flights[MAX_FLIGHTS];
  int num_flights;
  int num_bags;
  struct bag bags[MAX_BAGS];
};

void print_airport(struct airport *airport) {
  printf("Airport:\n");
  for (int i = 0; i < airport->num_flights; i++) {
    printf("  Flight %d:\n", airport->flights[i].id);
    printf("    Destination: %d\n", airport->flights[i].destination);
    printf("    Capacity: %d\n", airport->flights[i].capacity);
    printf("    Bags loaded: %d\n", airport->flights[i].bags_loaded);
     for (int j = 0; j < airport->flights[i].bags_loaded; j++) {
      printf("      Bag %d: weight %d\n", airport->flights[i].bags[j].id, airport->flights[i].bags[j].weight);
    }
  }
  printf("Bags:\n");
  for (int i = 0; i < airport->num_bags; i++) {
    printf("  Bag %d: flight %d, weight %d\n", airport->bags[i].id, airport->bags[i].flight, airport->bags[i].weight);
  }
}

int main() {
  struct airport airport;
  airport.num_flights = 0;
  airport.num_bags = 0;

  // Add some flights to the airport
  for (int i = 0; i < 5; i++) {
    struct flight flight;
    flight.id = i;
    flight.destination = rand() % 10;
    flight.capacity = rand() % 100;
    flight.bags_loaded = 0;
    airport.flights[airport.num_flights++] = flight;
  }

  // Add some bags to the airport
  for (int i = 0; i < 10; i++) {
    struct bag bag;
    bag.id = i;
    bag.flight = rand() % 5;
    bag.weight = rand() % 100;
    airport.bags[airport.num_bags++] = bag;
  }

  // Print the airport
  print_airport(&airport);

  return 0;
}