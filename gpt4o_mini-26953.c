//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct {
    char name[30];
    int value;
    int weight;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Inventory;

// Function to sort items based on their value-to-weight ratio
int compare(const void *a, const void *b) {
    double ratioA = ((Item *)a)->value / (double)((Item *)a)->weight;
    double ratioB = ((Item *)b)->value / (double)((Item *)b)->weight;
    return (ratioB - ratioA > 0) ? 1 : -1;
}

// Greedy Knapsack Function
void greedyKnapsack(Inventory *inventory, int maxWeight) {
    int currentWeight = 0, totalValue = 0;
    printf("Forager's Gear\n============================\n");

    for (int i = 0; i < inventory->count; i++) {
        if (currentWeight + inventory->items[i].weight <= maxWeight) {
            currentWeight += inventory->items[i].weight;
            totalValue += inventory->items[i].value;
            printf("Collected: %s (Value: %d, Weight: %d)\n", 
                    inventory->items[i].name, 
                    inventory->items[i].value, 
                    inventory->items[i].weight);
        }
    }

    printf("============================\n");
    printf("Total Weight: %d\n", currentWeight);
    printf("Total Value: %d\n", totalValue);
}

int main() {
    Inventory inventory;
    inventory.count = 0;

    // Simulated items found in the post-apocalyptic world
    Item items[] = {
        {"Canned Beans", 50, 2},
        {"Water Bottle", 30, 1},
        {"Survival Knife", 100, 3},
        {"Old Maps", 60, 1},
        {"First Aid Kit", 80, 2},
        {"Flashlight", 70, 2},
        {"Machete", 150, 4},
        {"Rations", 200, 5}
    };

    // Adding items to the inventory
    for (int i = 0; i < sizeof(items) / sizeof(items[0]); i++) {
        inventory.items[inventory.count++] = items[i];
    }
    
    // Maximum weight that can be carried
    int maxWeight = 10;

    // Sort items by value-to-weight ratio
    qsort(inventory.items, inventory.count, sizeof(Item), compare);

    // Run the greedy algorithm to select items
    greedyKnapsack(&inventory, maxWeight);

    return 0;
}