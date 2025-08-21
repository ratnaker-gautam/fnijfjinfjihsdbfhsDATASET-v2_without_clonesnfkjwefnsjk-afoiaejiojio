//Gemma-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSENGERS 100
#define MAX_BAGS 20
#define MAX_WEIGHT 50

typedef struct Passenger {
  char name[50];
  int numBags;
  int totalWeight;
} Passenger;

typedef struct Bag {
  char label[20];
  int weight;
} Bag;

void simulateBaggageHandling() {
  // Create an array of passengers
  Passenger passengers[MAX_PASSENGERS];

  // Create an array of bags
  Bag bags[MAX_BAGS];

  // Initialize the passengers and bags
  for (int i = 0; i < MAX_PASSENGERS; i++) {
    passengers[i].numBags = 0;
    passengers[i].totalWeight = 0;
  }

  for (int i = 0; i < MAX_BAGS; i++) {
    bags[i].weight = 0;
  }

  // Simulate passenger check-in
  int numPassengers = 0;
  while (numPassengers < MAX_PASSENGERS) {
    printf("Enter your name: ");
    scanf("%s", passengers[numPassengers].name);

    printf("Enter the number of bags you have: ");
    scanf("%d", &passengers[numPassengers].numBags);

    for (int i = 0; i < passengers[numPassengers].numBags; i++) {
      printf("Enter the label of your bag: ");
      scanf("%s", bags[numPassengers].label);

      printf("Enter the weight of your bag (in kilograms): ");
      scanf("%d", &bags[numPassengers].weight);

      passengers[numPassengers].totalWeight += bags[numPassengers].weight;
    }

    numPassengers++;
  }

  // Calculate the total weight of all passengers' baggage
  int totalWeight = 0;
  for (int i = 0; i < numPassengers; i++) {
    totalWeight += passengers[i].totalWeight;
  }

  // Print the total weight of baggage
  printf("Total weight of baggage: %d kilograms", totalWeight);
}

int main() {
  simulateBaggageHandling();

  return 0;
}