//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    int profit;
    int weight;
} Item;

// Comparison function to sort items according to their value-to-weight ratio
int compare(const void *a, const void *b) {
    Item *item1 = (Item *)a;
    Item *item2 = (Item *)b;
    double ratio1 = (double)item1->profit / (double)item1->weight;
    double ratio2 = (double)item2->profit / (double)item2->weight;
    
    return (ratio1 < ratio2) ? 1 : -1; // Sort in descending order
}

// Function to implement the Greedy approach for 0/1 Knapsack Problem
void knapsack(Item *items, int n, int capacity) {
    // Sort items by value-to-weight ratio
    qsort(items, n, sizeof(Item), compare);

    double totalProfit = 0.0;
    int totalWeight = 0;

    printf("Items selected (ID: Profit, Weight):\n");
    
    for (int i = 0; i < n; i++) {
        if (totalWeight + items[i].weight <= capacity) {
            totalWeight += items[i].weight;
            totalProfit += items[i].profit;
            printf("Item ID: %d, Profit: %d, Weight: %d\n", items[i].id, items[i].profit, items[i].weight);
        } else {
            printf("Item ID: %d, skipped (Profit: %d, Weight: %d) - not enough capacity left.\n", 
                   items[i].id, items[i].profit, items[i].weight);
        }
        
        if (totalWeight > capacity) {
            printf("Alert! Total weight exceeds capacity! (Current total weight: %d)\n", totalWeight);
            break;
        }
    }

    printf("Total Profit: %.2f\n", totalProfit);
}

// Function to generate mock data for items
void generateMockData(Item *items, int n) {
    for (int i = 0; i < n; i++) {
        items[i].id = i + 1;
        items[i].profit = rand() % 100 + 1; // Random profit between 1 and 100
        items[i].weight = rand() % 20 + 1; // Random weight between 1 and 20
    }
}

int main() {
    int n = 10; // Number of items
    int capacity = 50; // Capacity of the knapsack

    Item *items = (Item *)malloc(n * sizeof(Item));
    if (!items) {
        printf("Memory allocation failed\n");
        return 1; // Exit if memory allocation fails
    }

    generateMockData(items, n);
    
    printf("Generated Items (ID: Profit, Weight):\n");
    for (int i = 0; i < n; i++) {
        printf("Item ID: %d, Profit: %d, Weight: %d\n", items[i].id, items[i].profit, items[i].weight);
    }

    printf("\nStarting Knapsack Optimization...\n");
    knapsack(items, n, capacity);

    free(items); // Always free allocated memory
    return 0;
}