//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    int profit;
    int weight;
} Item;

int cmpProfitPerWeight(const void *a, const void *b) {
    // Calculate profit to weight ratio for comparison
    double r1 = ((Item*)a)->profit / (double)((Item*)a)->weight;
    double r2 = ((Item*)b)->profit / (double)((Item*)b)->weight;
    return (r2 > r1) - (r2 < r1);
}

void knapsackGreedy(Item* items, int n, int maxWeight) {
    // Sort items by profit-to-weight ratio
    qsort(items, n, sizeof(Item), cmpProfitPerWeight);

    int totalWeight = 0;
    double totalProfit = 0.0;
    printf("Selected items (id, profit, weight):\n");

    for (int i = 0; i < n; i++) {
        if (totalWeight + items[i].weight <= maxWeight) {
            totalWeight += items[i].weight;
            totalProfit += items[i].profit;
            printf("Item ID: %d, Profit: %d, Weight: %d\n", items[i].id, items[i].profit, items[i].weight);
        }
    }

    printf("Total weight in knapsack: %d\n", totalWeight);
    printf("Total profit from selected items: %.2f\n", totalProfit);
}

int main() {
    // Sample data for the knapsack problem
    int n = 5; // number of items
    Item items[] = {
        {1, 60, 10},
        {2, 100, 20},
        {3, 120, 30},
        {4, 90, 15},
        {5, 50, 25}
    };

    int maxWeight = 50;

    printf("Knapsack problem using Greedy Algorithm\n");
    printf("Max weight allowed: %d\n", maxWeight);
    printf("Total number of items: %d\n", n);

    knapsackGreedy(items, n, maxWeight);

    return 0;
}