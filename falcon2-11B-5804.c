//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// Define the weights and values of the items
int weights[5] = {10, 20, 30, 40, 50};
int values[5] = {60, 100, 120, 150, 180};

// Define the maximum weight the knapsack can hold
int max_weight = 50;

// Define the greedy algorithm function
int greedy_knapsack(int *weights, int *values, int max_weight) {
    int n = sizeof(weights) / sizeof(int); // Number of items

    // Initialize a variable to keep track of the total value
    int total_value = 0;

    // Sort the weights and values in descending order
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (weights[i] > weights[j]) {
                int temp = weights[i];
                weights[i] = weights[j];
                weights[j] = temp;

                int temp_value = values[i];
                values[i] = values[j];
                values[j] = temp_value;
            }
        }
    }

    // Apply the greedy algorithm to fill the knapsack
    int weight = 0;
    int index = 0;

    for (int i = 0; i < n; i++) {
        if (weight + weights[i] <= max_weight) {
            weight += weights[i];
            total_value += values[i];
        } else {
            if (weight + weights[index] <= max_weight) {
                weight += weights[index];
                total_value += values[index];
            }
            weight = weights[i];
            total_value += values[i];
        }

        index++;
    }

    // Return the total value
    return total_value;
}

int main() {
    int max_value = greedy_knapsack(weights, values, max_weight);
    printf("The maximum value is: %d\n", max_value);

    return 0;
}