//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int weight;
    int value;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Inventory;

void initializeInventory(Inventory *inv) {
    inv->count = 0;
}

void addItem(Inventory *inv, const char *name, int weight, int value) {
    if (inv->count < MAX_ITEMS) {
        strcpy(inv->items[inv->count].name, name);
        inv->items[inv->count].weight = weight;
        inv->items[inv->count].value = value;
        inv->count++;
    } else {
        printf("Inventory is full!\n");
    }
}

int compareItems(const void *a, const void *b) {
    float ratioA = ((Item *)a)->value / (float)((Item *)a)->weight;
    float ratioB = ((Item *)b)->value / (float)((Item *)b)->weight;
    return (ratioB - ratioA > 0) ? 1 : -1; // Sort in descending order
}

void greedyOptimize(Inventory *inv, int maxWeight) {
    qsort(inv->items, inv->count, sizeof(Item), compareItems);

    printf("Items selected for looting:\n");
    int totalValue = 0;
    int totalWeight = 0;

    for (int i = 0; i < inv->count; i++) {
        if (totalWeight + inv->items[i].weight <= maxWeight) {
            printf("Looted: %s (Weight: %d, Value: %d)\n", inv->items[i].name, inv->items[i].weight, inv->items[i].value);
            totalWeight += inv->items[i].weight;
            totalValue += inv->items[i].value;
        }
    }

    printf("Total weight of loot: %d\n", totalWeight);
    printf("Total value of loot: %d\n", totalValue);
}

int main() {
    Inventory inventory;
    initializeInventory(&inventory);

    // Post-apocalyptic artifacts
    addItem(&inventory, "Gas Mask", 3, 60);
    addItem(&inventory, "Canned Food", 5, 50);
    addItem(&inventory, "Military Ration", 4, 80);
    addItem(&inventory, "Scrap Metal", 2, 30);
    addItem(&inventory, "Water Bottle", 1, 20);
    addItem(&inventory, "Survival Knife", 2, 70);
    addItem(&inventory, "First Aid Kit", 2, 100);
    addItem(&inventory, "Radio", 3, 40);
    addItem(&inventory, "Map", 1, 10);
    addItem(&inventory, "Flashlight", 2, 25);

    int maxCarryWeight = 10;
    printf("In this desolate world, you can carry %d weight.\n", maxCarryWeight);

    greedyOptimize(&inventory, maxCarryWeight);

    return 0;
}