//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CYBER_ITEMS 100
#define MAX_INPUT_LENGTH 256

typedef struct {
    char name[MAX_INPUT_LENGTH];
    int cost;
    int usefulness;
} CyberItem;

typedef struct {
    CyberItem items[MAX_CYBER_ITEMS];
    int itemCount;
} Inventory;

void addItem(Inventory* inventory, const char* name, int cost, int usefulness) {
    if (inventory->itemCount < MAX_CYBER_ITEMS) {
        strncpy(inventory->items[inventory->itemCount].name, name, MAX_INPUT_LENGTH);
        inventory->items[inventory->itemCount].cost = cost;
        inventory->items[inventory->itemCount].usefulness = usefulness;
        inventory->itemCount++;
    }
}

int compareUsefulness(const void* a, const void* b) {
    return ((double)((CyberItem*)b)->usefulness / ((CyberItem*)b)->cost) -
           ((double)((CyberItem*)a)->usefulness / ((CyberItem*)a)->cost);
}

void displayInventory(const Inventory* inventory) {
    printf("Cyber Inventory:\n");
    for (int i = 0; i < inventory->itemCount; i++) {
        printf("Item: %s | Cost: %d | Usefulness: %d\n",
               inventory->items[i].name,
               inventory->items[i].cost,
               inventory->items[i].usefulness);
    }
}

void selectItems(Inventory* inventory, int budget) {
    qsort(inventory->items, inventory->itemCount, sizeof(CyberItem), compareUsefulness);

    printf("Optimal Selection within budget of %d:\n", budget);
    int totalSpent = 0;
    for (int i = 0; i < inventory->itemCount; i++) {
        if (totalSpent + inventory->items[i].cost <= budget) {
            totalSpent += inventory->items[i].cost;
            printf("Selected: %s | Cost: %d | Usefulness: %d\n",
                   inventory->items[i].name,
                   inventory->items[i].cost,
                   inventory->items[i].usefulness);
        }
    }
    printf("Total spent: %d\n", totalSpent);
}

int main() {
    Inventory inventory;
    inventory.itemCount = 0;

    // Adding items to the inventory
    addItem(&inventory, "Neural Enhancer", 1000, 80);
    addItem(&inventory, "Retinal Augmentation", 1500, 120);
    addItem(&inventory, "Cybernetic Arm", 5000, 300);
    addItem(&inventory, "Holo-Interface", 750, 70);
    addItem(&inventory, "Augmented Reality Goggles", 1200, 90);
    addItem(&inventory, "Nano-Armor", 2000, 150);
    addItem(&inventory, "Subdermal Plating", 3500, 250);
    addItem(&inventory, "Bio-Monitor", 800, 60);
    addItem(&inventory, "Electric Blade", 4500, 200);
    addItem(&inventory, "Mind-Mapping Device", 3000, 210);

    // Display initial inventory
    displayInventory(&inventory);
    
    // Set a budget based on the user's input
    int budget;
    printf("Enter your budget for cyber-enhancements: ");
    scanf("%d", &budget);

    // Select items based on the budget using a greedy approach
    selectItems(&inventory, budget);

    return 0;
}