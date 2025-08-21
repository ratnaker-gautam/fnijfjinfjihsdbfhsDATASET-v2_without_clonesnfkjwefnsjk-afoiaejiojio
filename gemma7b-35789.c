//Gemma-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>

int main()
{
  // Define baggage handling area
  int baggage_area = 100;

  // Create a baggage cart
  int baggage_cart = 0;

  // Simulate baggage arrival
  int arrival_num = 0;
  while (arrival_num < 5)
  {
    // Generate random baggage weight
    int weight = rand() % 20;

    // Check if the baggage cart is available
    if (baggage_cart == 0)
    {
      // Wait for the baggage cart to become available
      printf("Waiting for baggage cart...");
      sleep(1);
    }

    // Load the baggage onto the cart
    baggage_cart++;
    arrival_num++;
    printf("Baggage %d loaded. Total weight: %d kg\n", arrival_num, weight + baggage_cart);
  }

  // Simulate baggage departure
  int departure_num = 0;
  while (departure_num < 3)
  {
    // Check if the baggage cart is not empty
    if (baggage_cart > 0)
    {
      // Unload the baggage from the cart
      baggage_cart--;
      departure_num++;
      printf("Baggage %d unloaded. Total weight: %d kg\n", departure_num, baggage_cart);
    }
  }

  // Print final status
  printf("Baggage handling complete. Total weight: %d kg\n", baggage_cart);

  return 0;
}