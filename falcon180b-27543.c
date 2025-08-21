//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_ITEMS 100

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    int value;
} Item;

typedef struct {
    char name[MAX_NAME_LEN];
    Item inventory[MAX_ITEMS];
    int numItems;
} Merchant;

void initMerchant(Merchant* m) {
    strcpy(m->name, "Unknown");
    m->numItems = 0;
}

void addItem(Merchant* m, const char* name, int quantity, int value) {
    if (m->numItems >= MAX_ITEMS) {
        printf("Merchant %s's inventory is full.\n", m->name);
        return;
    }

    strcpy(m->inventory[m->numItems].name, name);
    m->inventory[m->numItems].quantity = quantity;
    m->inventory[m->numItems].value = value;

    m->numItems++;
}

void displayInventory(const Merchant* m) {
    if (m->numItems == 0) {
        printf("Merchant %s has no items in their inventory.\n", m->name);
        return;
    }

    printf("Merchant %s's inventory:\n", m->name);
    for (int i = 0; i < m->numItems; i++) {
        printf("- %s (Quantity: %d, Value: %d)\n", m->inventory[i].name, m->inventory[i].quantity, m->inventory[i].value);
    }
}

int main() {
    Merchant player;
    initMerchant(&player);

    while (1) {
        printf("What would you like to do?\n");
        printf("1. Add item to inventory\n");
        printf("2. Display inventory\n");
        printf("3. Quit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1: {
            char name[MAX_NAME_LEN];
            int quantity, value;

            printf("Enter the name of the item:\n");
            scanf("%s", name);

            printf("Enter the quantity of the item:\n");
            scanf("%d", &quantity);

            printf("Enter the value of the item:\n");
            scanf("%d", &value);

            addItem(&player, name, quantity, value);
            break;
        }

        case 2:
            displayInventory(&player);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}