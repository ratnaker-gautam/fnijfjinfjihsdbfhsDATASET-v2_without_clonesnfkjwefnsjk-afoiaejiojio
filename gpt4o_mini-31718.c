//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: beginner-friendly
#include <stdio.h>

typedef struct {
    int weight;
    int value;
    float ratio;  // Value to weight ratio
} Item;

// Function to compare two items based on their value-to-weight ratio
int compare(const void *a, const void *b) {
    Item *itemA = (Item *)a;
    Item *itemB = (Item *)b;
    return (itemB->ratio > itemA->ratio) - (itemB->ratio < itemA->ratio);
}

// Function to calculate the maximum value that can be carried in the knapsack
float fractionalKnapsack(int capacity, Item items[], int n) {
    // Sort items based on the value to weight ratio in descending order
    qsort(items, n, sizeof(Item), compare);

    float totalValue = 0.0;  // Total value we can take in the knapsack

    for (int i = 0; i < n; i++) {
        if (items[i].weight <= capacity) {
            // If the item's weight is less than or equal to the capacity, take it all
            totalValue += items[i].value;
            capacity -= items[i].weight;  // Decrease the remaining capacity
        } else {
            // We can only take a fraction of the current item
            totalValue += items[i].ratio * capacity;  // Add the value of the fraction
            break;  // The knapsack is full
        }
    }

    return totalValue;  // Return the maximum value attained
}

int main() {
    int n;  // Number of items
    int capacity;  // Capacity of the knapsack

    printf("Enter the number of items: ");
    scanf("%d", &n);

    Item items[n];  // Array to hold items

    // Input item weights and values
    for (int i = 0; i < n; i++) {
        printf("Enter weight and value for item %d: ", i + 1);
        scanf("%d %d", &items[i].weight, &items[i].value);
        items[i].ratio = (float)items[i].value / items[i].weight;  // Calculate ratio
    }

    printf("Enter the capacity of the knapsack: ");
    scanf("%d", &capacity);

    float maxValue = fractionalKnapsack(capacity, items, n);
    printf("Maximum value that can be achieved: %.2f\n", maxValue);

    return 0;  // Indicate that the program ended successfully
}