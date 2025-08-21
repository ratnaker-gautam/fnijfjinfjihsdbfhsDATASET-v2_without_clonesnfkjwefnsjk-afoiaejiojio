//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PIZZA_DIAMETER 12
#define PIZZA_TOppings "cheese, pepperoni, mushroom, onion, bellpepper"

// Global variables
int pizza_orders = 0;
int pizza_toppings_used = 0;
int pizza_diameter = PIZZA_DIAMETER;

// Function to generate a random topping
void random_topping() {
  int topping_index = rand() % strlen(PIZZA_TOppings);
  pizza_toppings_used++;
  printf("Topping: %c\n", PIZZA_TOppings[topping_index]);
}

// Function to create a pizza
void make_pizza() {
  printf("Order #%d: Pizza %s\n", pizza_orders++, "Pizza #");
  // Generate random toppings
  for (int i = 0; i < 5; i++) {
    random_topping();
  }
  // Calculate pizza size
  double pizza_area = PIZZA_DIAMETER * PIZZA_DIAMETER * 3.14159;
  printf("Pizza area: %f square inches\n", pizza_area);
}

// Function to deliver the pizza
void deliver_pizza() {
  printf("Delivering pizza...\n");
  // Simulate delivery time
  sleep(rand() % 5 + 1);
  printf("Pizza delivered! 🍕👍\n");
}

int main() {
  srand(time(NULL)); // seed random number generator

  // Loop to handle multiple orders
  for (int i = 0; i < 10; i++) {
    make_pizza();
    deliver_pizza();
  }

  printf("Pizza party over! 🍻👍\n");
  return 0;
}