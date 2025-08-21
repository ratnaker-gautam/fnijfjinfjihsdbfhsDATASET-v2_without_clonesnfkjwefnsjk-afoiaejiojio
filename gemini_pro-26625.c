//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10

struct bag {
  int id;
  int weight;
  char destination[32];
};

struct flight {
  int id;
  char destination[32];
  struct bag bags[MAX_BAGS];
  int num_bags;
};

struct airport {
  struct flight flights[MAX_FLIGHTS];
  int num_flights;
};

void add_bag(struct airport *airport, struct bag *bag) {
  for (int i = 0; i < airport->num_flights; i++) {
    if (strcmp(bag->destination, airport->flights[i].destination) == 0) {
      airport->flights[i].bags[airport->flights[i].num_bags++] = *bag;
      return;
    }
  }
}

void print_airport(struct airport *airport) {
  for (int i = 0; i < airport->num_flights; i++) {
    printf("Flight %d to %s:\n", airport->flights[i].id, airport->flights[i].destination);
    for (int j = 0; j < airport->flights[i].num_bags; j++) {
      printf("  Bag %d: weight = %d kg\n", airport->flights[i].bags[j].id, airport->flights[i].bags[j].weight);
    }
  }
}

int main() {
  // Create an airport
  struct airport airport;
  airport.num_flights = 0;

  // Add some flights to the airport
  struct flight flight1;
  flight1.id = 1;
  strcpy(flight1.destination, "New York");
  flight1.num_bags = 0;
  airport.flights[airport.num_flights++] = flight1;

  struct flight flight2;
  flight2.id = 2;
  strcpy(flight2.destination, "London");
  flight2.num_bags = 0;
  airport.flights[airport.num_flights++] = flight2;

  // Add some bags to the airport
  struct bag bag1;
  bag1.id = 1;
  bag1.weight = 20;
  strcpy(bag1.destination, "New York");
  add_bag(&airport, &bag1);

  struct bag bag2;
  bag2.id = 2;
  bag2.weight = 30;
  strcpy(bag2.destination, "London");
  add_bag(&airport, &bag2);

  // Print the airport
  print_airport(&airport);

  return 0;
}