//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGGAGE 100
#define MAX_PASSENGERS 100

typedef struct {
  char name[30];
  int checked_baggage;
  int carry_on_baggage;
} passenger;

typedef struct {
  passenger passengers[MAX_PASSENGERS];
  int num_passengers;
  int checked_baggage;
  int carry_on_baggage;
} flight;

int main() {
  srand(time(NULL));

  flight flights[3];
  int i, j;

  // Initialize flight 1
  flights[0].num_passengers = 10;
  for (i = 0; i < flights[0].num_passengers; i++) {
    flights[0].passengers[i].checked_baggage = rand() % 3 + 1;
    flights[0].passengers[i].carry_on_baggage = rand() % 2 + 1;
  }

  // Initialize flight 2
  flights[1].num_passengers = 20;
  for (i = 0; i < flights[1].num_passengers; i++) {
    flights[1].passengers[i].checked_baggage = rand() % 4 + 1;
    flights[1].passengers[i].carry_on_baggage = rand() % 3 + 1;
  }

  // Initialize flight 3
  flights[2].num_passengers = 30;
  for (i = 0; i < flights[2].num_passengers; i++) {
    flights[2].passengers[i].checked_baggage = rand() % 5 + 1;
    flights[2].passengers[i].carry_on_baggage = rand() % 4 + 1;
  }

  // Calculate total baggage for each flight
  for (i = 0; i < 3; i++) {
    flights[i].checked_baggage = 0;
    flights[i].carry_on_baggage = 0;
    for (j = 0; j < flights[i].num_passengers; j++) {
      flights[i].checked_baggage += flights[i].passengers[j].checked_baggage;
      flights[i].carry_on_baggage += flights[i].passengers[j].carry_on_baggage;
    }
  }

  // Print total baggage for each flight
  for (i = 0; i < 3; i++) {
    printf("Flight %d: checked baggage = %d, carry-on baggage = %d\n", i + 1, flights[i].checked_baggage, flights[i].carry_on_baggage);
  }

  return 0;
}