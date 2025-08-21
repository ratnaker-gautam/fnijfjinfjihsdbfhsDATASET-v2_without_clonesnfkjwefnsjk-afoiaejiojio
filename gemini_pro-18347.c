//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

// Array of item weights
int weights[] = {2, 5, 1, 3, 4};
// Array of item values
int values[] = {10, 50, 15, 25, 30};
// Maximum capacity of the knapsack
int capacity = 10;

// Function to compare items by value-to-weight ratio
int compare(const void *a, const void *b) {
  int *item1 = (int *)a;
  int *item2 = (int *)b;
  return (values[item1[0]] / weights[item1[0]]) - (values[item2[0]] / weights[item2[0]]);
}

// Function to find the maximum value that can be obtained by filling the knapsack
int knapsack() {
  // Sort the items in decreasing order of value-to-weight ratio
  qsort(weights, sizeof(weights) / sizeof(int), sizeof(int), compare);

  // Initialize the total value of items in the knapsack to 0
  int totalValue = 0;
  // Initialize the remaining capacity of the knapsack to its maximum capacity
  int remainingCapacity = capacity;

  // Iterate over the items in sorted order
  for (int i = 0; i < sizeof(weights) / sizeof(int); i++) {
    // If the current item can fit in the remaining capacity of the knapsack
    if (weights[i] <= remainingCapacity) {
      // Add the value of the current item to the total value
      totalValue += values[i];
      // Subtract the weight of the current item from the remaining capacity
      remainingCapacity -= weights[i];
    } else {
      // If the current item cannot fit in the remaining capacity of the knapsack, add a fraction of the item's value to the total value
      totalValue += (values[i] / weights[i]) * remainingCapacity;
      // Set the remaining capacity to 0
      remainingCapacity = 0;
      // Break out of the loop to avoid adding more items
      break;
    }
  }

  // Return the total value of items in the knapsack
  return totalValue;
}

int main() {
  // Calculate the maximum value that can be obtained by filling the knapsack
  int maxValue = knapsack();

  // Print the maximum value
  printf("The maximum value that can be obtained by filling the knapsack is: %d\n", maxValue);

  return 0;
}