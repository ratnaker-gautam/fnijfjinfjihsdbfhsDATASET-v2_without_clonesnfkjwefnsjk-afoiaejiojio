//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define some constants and variables
#define PIZZA_PIECE_COUNT 8
#define PIZZA_TOPPINGS 5
#define PIZZA_SIZE 14
#define PIZZA_PRICE 15.99

int main() {
  // Declare some variables to store the pizza toppings
  int toppings[PIZZA_TOPPINGS] = {0};

  // Declare a 2D array to store the pizza slices
  int slices[PIZZA_SIZE][PIZZA_PIECE_COUNT] = {{0}};

  // Initialize the pizza slices with random toppings
  for (int i = 0; i < PIZZA_SIZE; i++) {
    for (int j = 0; j < PIZZA_PIECE_COUNT; j++) {
      // Generate a random topping index
      int topping_index = rand() % PIZZA_TOPPINGS;
      // Assign the random topping to the current slice
      slices[i][j] = toppings[topping_index];
    }
  }

  // Print the pizza slices with their toppings
  for (int i = 0; i < PIZZA_SIZE; i++) {
    for (int j = 0; j < PIZZA_PIECE_COUNT; j++) {
      printf("%d", slices[i][j]);
      if (j < PIZZA_PIECE_COUNT - 1) {
        printf(" %c", ' ');
      }
    }
    printf("\n");
  }

  // Calculate the total price of the pizza
  int total_price = 0;
  for (int i = 0; i < PIZZA_SIZE; i++) {
    for (int j = 0; j < PIZZA_PIECE_COUNT; j++) {
      total_price += slices[i][j] * PIZZA_PRICE;
    }
  }

  // Print the total price of the pizza
  printf("Total price: %d\n", total_price);

  return 0;
}