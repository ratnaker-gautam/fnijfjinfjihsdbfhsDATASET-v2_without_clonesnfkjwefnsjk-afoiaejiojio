//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_MERCHANTS 10
#define MAX_CREDITS 1000

typedef struct {
    int id;
    char name[50];
    float price;
    float rating;
} Item;

typedef struct {
    int id;
    char name[50];
    Item inventory[MAX_ITEMS];
    int numItems;
} Merchant;

typedef struct {
    int credits;
    Item backpack[MAX_ITEMS];
    int numBackpackItems;
} Runner;

float calculateTotalValue(Runner *runner) {
    float total = 0;
    for (int i = 0; i < runner->numBackpackItems; i++) {
        total += runner->backpack[i].price;
    }
    return total;
}

void printBackpack(Runner *runner) {
    printf("Runner's Backpack:\n");
    for (int i = 0; i < runner->numBackpackItems; i++) {
        printf("- %s: $%.2f\n", runner->backpack[i].name, runner->backpack[i].price);
    }
    printf("Total Value: $%.2f\n", calculateTotalValue(runner));
}

void addItemToBackpack(Runner *runner, Item item) {
    if (runner->numBackpackItems < MAX_ITEMS) {
        runner->backpack[runner->numBackpackItems++] = item;
        runner->credits -= item.price;
    }
}

int compareItems(const void *a, const void *b) {
    Item *itemA = (Item *)a;
    Item *itemB = (Item *)b;
    return (itemB->rating > itemA->rating) - (itemB->rating < itemA->rating);
}

void greedyPurchase(Runner *runner, Merchant *merchants, int numMerchants) {
    Item items[MAX_ITEMS];
    int totalItems = 0;

    // Collect all items from merchants
    for (int i = 0; i < numMerchants; i++) {
        for (int j = 0; j < merchants[i].numItems; j++) {
            items[totalItems++] = merchants[i].inventory[j];
        }
    }

    // Sort items based on rating (higher is better)
    qsort(items, totalItems, sizeof(Item), compareItems);

    printf("Purchasing items for the Runner...\n");

    // Purchase items with the highest rating within the credit limit
    for (int i = 0; i < totalItems; i++) {
        if (runner->credits >= items[i].price) {
            addItemToBackpack(runner, items[i]);
            printf("Purchased %s for $%.2f\n", items[i].name, items[i].price);
        }
    }
}

void initializeMerchants(Merchant *merchants) {
    // Example Merchant data
    merchants[0] = (Merchant){1, "Cyber Trader", {{"NeuroLink", 250.0, 4.8}, {"JetPack", 450.0, 4.6}}, 2};
    merchants[1] = (Merchant){2, "Tech Emporium", {{"Holo-Projector", 300.0, 4.7}, {"HyperDrive", 550.0, 4.9}}, 2};
    merchants[2] = (Merchant){3, "Cybernetic Bazaar", {{"NanoDrones", 175.0, 4.4}, {"SmartGoggles", 120.0, 4.5}}, 2};
}

int main() {
    Runner runner = {MAX_CREDITS, {}, 0};
    Merchant merchants[MAX_MERCHANTS];
    initializeMerchants(merchants);

    printf("Welcome to the Night City!\n");
    printf("You have $%d credits to spend.\n", runner.credits);

    greedyPurchase(&runner, merchants, 3);
    printBackpack(&runner);

    return 0;
}