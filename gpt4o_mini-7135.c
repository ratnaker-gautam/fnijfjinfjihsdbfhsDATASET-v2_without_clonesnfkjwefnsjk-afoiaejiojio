//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESOURCES 5
#define MAX_TRADES 50

typedef struct {
    char name[20];
    int quantity;
} Resource;

typedef struct {
    char item[20];
    int amount;
} Trade;

Resource resources[MAX_RESOURCES];
Trade trades[MAX_TRADES];
int resourceCount = 0, tradeCount = 0;

void initializeResources() {
    strcpy(resources[0].name, "Food");
    resources[0].quantity = 0;
    strcpy(resources[1].name, "Water");
    resources[1].quantity = 0;
    strcpy(resources[2].name, "Ammunition");
    resources[2].quantity = 0;
    strcpy(resources[3].name, "Medical Supplies");
    resources[3].quantity = 0;
    strcpy(resources[4].name, "Fuel");
    resources[4].quantity = 0;
    resourceCount = 5;
}

void displayResources() {
    printf("\n--- Resource Inventory ---\n");
    for (int i = 0; i < resourceCount; i++) {
        printf("%s: %d\n", resources[i].name, resources[i].quantity);
    }
}

void addResource() {
    char name[20];
    int amount;
    printf("Enter resource name (e.g., Food, Water): ");
    scanf("%s", name);
    printf("Enter the amount to add: ");
    scanf("%d", &amount);

    for (int i = 0; i < resourceCount; i++) {
        if (strcmp(resources[i].name, name) == 0) {
            resources[i].quantity += amount;
            printf("%s increased by %d. Current: %d\n", resources[i].name, amount, resources[i].quantity);
            return;
        }
    }
    printf("Resource not found!\n");
}

void tradeResource() {
    char item[20];
    int amount;
    printf("Enter item to trade: ");
    scanf("%s", item);
    printf("Enter amount: ");
    scanf("%d", &amount);

    if (tradeCount < MAX_TRADES) {
        strcpy(trades[tradeCount].item, item);
        trades[tradeCount].amount = amount;
        tradeCount++;
        printf("Trade recorded: %s for %d units.\n", item, amount);
    } else {
        printf("Trade history full. Unable to record trade.\n");
    }
}

void viewTrades() {
    printf("\n--- Trade History ---\n");
    for (int i = 0; i < tradeCount; i++) {
        printf("Trade %d: %s for %d units\n", i + 1, trades[i].item, trades[i].amount);
    }
}

void showMenu() {
    printf("\n--- Personal Finance Planner ---\n");
    printf("1. View Resources\n");
    printf("2. Add Resource\n");
    printf("3. Record Trade\n");
    printf("4. View Trade History\n");
    printf("5. Quit\n");
    printf("Select an option: ");
}

int main() {
    int choice;
    initializeResources();

    while (1) {
        showMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayResources();
                break;
            case 2:
                addResource();
                break;
            case 3:
                tradeResource();
                break;
            case 4:
                viewTrades();
                break;
            case 5:
                printf("Time to scavenge!\n");
                exit(0);
            default:
                printf("Invalid choice, try again.\n");
                break;
        }
    }

    return 0;
}