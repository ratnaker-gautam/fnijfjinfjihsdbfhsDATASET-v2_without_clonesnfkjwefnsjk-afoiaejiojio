//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BAGGAGE_ITEMS 10

// Structure to store baggage items
typedef struct {
  char name[50];
  int weight;
  int cost;
} BaggageItem;

// Function to print baggage items
void printBaggageItems(BaggageItem items[], int count) {
  for (int i = 0; i < count; i++) {
    printf("%s (%d kg, $%d)\n", items[i].name, items[i].weight, items[i].cost);
  }
}

// Function to sort baggage items by weight
void sortBaggageItems(BaggageItem items[], int count) {
  for (int i = 0; i < count - 1; i++) {
    for (int j = i + 1; j < count; j++) {
      if (items[i].weight > items[j].weight) {
        BaggageItem temp = items[i];
        items[i] = items[j];
        items[j] = temp;
      }
    }
  }
}

// Function to calculate total cost of baggage items
int calculateTotalCost(BaggageItem items[], int count) {
  int totalCost = 0;
  for (int i = 0; i < count; i++) {
    totalCost += items[i].cost;
  }
  return totalCost;
}

int main() {
  // Create an array of baggage items
  BaggageItem items[MAX_BAGGAGE_ITEMS] = {
    {"Laptop", 3, 200},
    {"Tablet", 1, 100},
    {"Books", 2, 50},
    {"Clothing", 4, 150},
    {"Toiletries", 1, 50},
    {"Shoes", 2, 100},
    {"Toys", 1, 200},
    {"Miscellaneous", 1, 100}
  };

  // Print the baggage items
  printBaggageItems(items, MAX_BAGGAGE_ITEMS);

  // Sort the baggage items by weight
  sortBaggageItems(items, MAX_BAGGAGE_ITEMS);

  // Print the sorted baggage items
  printBaggageItems(items, MAX_BAGGAGE_ITEMS);

  // Calculate the total cost of the baggage items
  int totalCost = calculateTotalCost(items, MAX_BAGGAGE_ITEMS);

  // Print the total cost
  printf("Total cost: $%d\n", totalCost);

  return 0;
}