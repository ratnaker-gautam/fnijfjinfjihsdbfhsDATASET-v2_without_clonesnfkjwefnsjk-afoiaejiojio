//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>

struct Item {
    int value;
    int weight;
};

// Function to compare two items based on value-to-weight ratio
int comparison(const void *a, const void *b) {
    double r1 = (double)((struct Item *)a)->value / ((struct Item *)a)->weight;
    double r2 = (double)((struct Item *)b)->value / ((struct Item *)b)->weight;
    if (r1 < r2) return 1;
    else if (r1 > r2) return -1;
    return 0;
}

// Function to implement the Greedy algorithm for the Fractional Knapsack Problem
double fractionalKnapsack(int capacity, struct Item arr[], int n) {
    // Sort items by value-to-weight ratio in decreasing order
    qsort(arr, n, sizeof(arr[0]), comparison);

    double totalValue = 0.0; // Total value of knapsack
    for (int i = 0; i < n; i++) {
        if (arr[i].weight <= capacity) {
            // If the entire item can be taken
            capacity -= arr[i].weight;
            totalValue += arr[i].value;
        } else {
            // If the item cannot be taken fully
            totalValue += arr[i].value * ((double)capacity / arr[i].weight);
            break; // Knapsack is full
        }
    }
    return totalValue;
}

// Main function to execute the program
int main() {
    int n = 4; // Number of items
    struct Item arr[] = {
        {60, 10},
        {100, 20},
        {120, 30},
        {240, 40}
    };
    
    int capacity = 50; // Knapsack capacity

    double maxValue = fractionalKnapsack(capacity, arr, n);
    printf("Maximum value achievable in the knapsack: %.2f\n", maxValue);

    return 0;
}