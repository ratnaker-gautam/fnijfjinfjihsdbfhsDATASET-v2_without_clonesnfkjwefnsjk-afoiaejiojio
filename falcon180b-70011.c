//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Item;

void init_items(Item items[]) {
    strcpy(items[0].name, "Bandages");
    items[0].quantity = 50;
    items[0].price = 1.0;

    strcpy(items[1].name, "Healing Potion");
    items[1].quantity = 20;
    items[1].price = 5.0;

    strcpy(items[2].name, "Antidote");
    items[2].quantity = 10;
    items[2].price = 10.0;
}

void display_items(Item items[]) {
    printf("Item Name\tQuantity\tPrice\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s\t%d\t%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void purchase_item(Item items[], int choice, float amount_paid) {
    if (choice >= 0 && choice < MAX_ITEMS && items[choice].quantity > 0) {
        if (amount_paid >= items[choice].price) {
            items[choice].quantity--;
            printf("You have purchased %s for %.2f gold.\n", items[choice].name, items[choice].price);
        } else {
            printf("Insufficient funds.\n");
        }
    } else {
        printf("Invalid selection.\n");
    }
}

int main() {
    Item items[MAX_ITEMS];
    init_items(items);

    while (1) {
        display_items(items);

        int choice;
        scanf("%d", &choice);

        float amount_paid;
        printf("Enter amount paid: ");
        scanf("%f", &amount_paid);

        purchase_item(items, choice, amount_paid);

        if (choice == -1) {
            break;
        }
    }

    return 0;
}