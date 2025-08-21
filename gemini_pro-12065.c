//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Structure to represent an item
typedef struct item {
  int weight;
  int value;
} Item;

// Compare function for qsort()
int compare_items(const void* a, const void* b) {
  Item* item1 = (Item*)a;
  Item* item2 = (Item*)b;

  // Sort items in descending order of value-to-weight ratio
  return (item2->value / item2->weight) - (item1->value / item1->weight);
}

int main() {
  // Initialize the set of items
  int num_items = 6;
  Item items[] = {
    {10, 60},
    {20, 100},
    {30, 120},
    {40, 140},
    {50, 160},
    {60, 180},
  };

  // Sort the items in descending order of value-to-weight ratio
  qsort(items, num_items, sizeof(Item), compare_items);

  // Initialize the capacity of the knapsack
  int knapsack_capacity = 50;

  // Initialize the total value of the items in the knapsack
  int total_value = 0;

  // Iteratively add items to the knapsack until it reaches capacity
  for (int i = 0; i < num_items; i++) {
    Item item = items[i];

    if (item.weight <= knapsack_capacity) {
      // Add the item to the knapsack
      knapsack_capacity -= item.weight;
      total_value += item.value;
    } else {
      // Break out of the loop if the item doesn't fit in the knapsack
      break;
    }
  }

  // Print the total value of the items in the knapsack
  printf("Total value: %d\n", total_value);

  return 0;
}