//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_ITEMS 1000
#define MIN_SUPPORT 5

// Function to calculate the surprise of an itemset
int surprise(int itemset[], int size) {
  int i, j, support = 0;
  for (i = 0; i < size; i++) {
    for (j = i + 1; j < size; j++) {
      if (itemset[i] == itemset[j]) {
        support++;
      }
    }
  }
  return support / (size * (size - 1) / 2);
}

// Function to generate a random dataset
void generate_dataset(int *data, int size) {
  int i, j, item;
  for (i = 0; i < size; i++) {
    data[i] = i % 10;
  }
  for (j = 0; j < size; j++) {
    item = rand() % 10;
    data[j] = item;
  }
}

int main() {
  int data[MAX_ITEMS];
  int size = sizeof(data) / sizeof(data[0]);

  // Generate a random dataset
  generate_dataset(data, size);

  // Find the frequent itemsets
  int freq[MAX_ITEMS];
  memset(freq, 0, sizeof(freq));
  for (int i = 0; i < size; i++) {
    freq[data[i]]++;
  }
  for (int i = 1; i < size; i++) {
    if (freq[data[i]] < MIN_SUPPORT) {
      freq[data[i]] = 0;
    }
  }

  // Calculate the surprise of each itemset
  int surprise_array[size];
  for (int i = 0; i < size; i++) {
    surprise_array[i] = surprise(data, i);
  }

  // Print the surprised itemsets
  for (int i = 0; i < size; i++) {
    if (surprise_array[i] > 0) {
      printf("Itemset %d: %d\n", i, surprise_array[i]);
    }
  }

  return 0;
}