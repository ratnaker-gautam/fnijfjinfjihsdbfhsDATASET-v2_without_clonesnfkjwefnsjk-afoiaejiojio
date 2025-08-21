//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Greedy approach to solve the fractional knapsack problem
double fractionalKnapsack(int W, int n, double values[], double weights[]) {
    // Sort the items in decreasing order of value per unit weight
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if ((values[j] / weights[j]) < (values[j + 1] / weights[j + 1])) {
                double temp1 = values[j];
                values[j] = values[j + 1];
                values[j + 1] = temp1;

                double temp2 = weights[j];
                weights[j] = weights[j + 1];
                weights[j + 1] = temp2;
            }
        }
    }

    // Initialize the total value and the remaining capacity
    double totalValue = 0.0;
    int remainingCapacity = W;

    // Iterate through the items in decreasing order of value per unit weight
    for (int i = 0; i < n; i++) {
        // If the remaining capacity is greater than the weight of the current item, add the entire item to the knapsack
        if (remainingCapacity >= weights[i]) {
            totalValue += values[i];
            remainingCapacity -= weights[i];
        }
        // Otherwise, add a fraction of the current item to the knapsack
        else {
            totalValue += (values[i] / weights[i]) * remainingCapacity;
            remainingCapacity = 0;
        }
    }

    // Return the total value of the items in the knapsack
    return totalValue;
}

// Driver code to test the fractionalKnapsack function
int main() {
    int W = 50; // Knapsack capacity
    int n = 3; // Number of items
    double values[] = {60, 100, 120}; // Item values
    double weights[] = {10, 20, 30}; // Item weights

    // Calculate the maximum value that can be obtained
    double maxValue = fractionalKnapsack(W, n, values, weights);

    // Print the maximum value
    printf("The maximum value that can be obtained is: %lf\n", maxValue);

    return 0;
}