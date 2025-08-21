//Gemma-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: creative
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_PASSENGERS 10
#define MAX_BAG_WEIGHT 20

typedef struct Passenger {
  char name[20];
  int numBags;
  int bagWeight[MAX_BAG_WEIGHT];
} Passenger;

void simulateBaggageHandling() {
  srand(time(NULL));

  // Create a list of passengers
  Passenger passengers[MAX_PASSENGERS];

  // Assign passengers to the list
  for (int i = 0; i < MAX_PASSENGERS; i++) {
    passengers[i].numBags = rand() % 3 + 1;
    for (int j = 0; j < passengers[i].numBags; j++) {
      passengers[i].bagWeight[j] = rand() % MAX_BAG_WEIGHT + 10;
    }
  }

  // Calculate the total weight of baggage
  int totalWeight = 0;
  for (int i = 0; i < MAX_PASSENGERS; i++) {
    for (int j = 0; j < passengers[i].numBags; j++) {
      totalWeight += passengers[i].bagWeight[j];
    }
  }

  // Print the total weight of baggage
  printf("Total weight of baggage: %d kg\n", totalWeight);

  // Calculate the average weight of baggage per passenger
  int averageWeight = totalWeight / MAX_PASSENGERS;

  // Print the average weight of baggage per passenger
  printf("Average weight of baggage per passenger: %d kg\n", averageWeight);
}

int main() {
  simulateBaggageHandling();

  return 0;
}