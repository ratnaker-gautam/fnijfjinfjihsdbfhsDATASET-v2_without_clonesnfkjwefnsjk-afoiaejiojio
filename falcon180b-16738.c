//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_TYPES 10

typedef struct {
    int id;
    char name[50];
    int quantity;
    int price;
} Item;

typedef struct {
    int id;
    char name[50];
    Item items[MAX_ITEMS];
} Shop;

void init_shop(Shop* shop) {
    shop->id = 0;
    shop->name[0] = '\0';
    for (int i = 0; i < MAX_ITEMS; i++) {
        shop->items[i].id = 0;
        shop->items[i].name[0] = '\0';
        shop->items[i].quantity = 0;
        shop->items[i].price = 0;
    }
}

void add_item(Shop* shop, int id, char* name, int quantity, int price) {
    int i = 0;
    while (i < MAX_ITEMS && shop->items[i].id!= 0) {
        i++;
    }
    if (i == MAX_ITEMS) {
        printf("Error: Shop is full.\n");
        return;
    }
    shop->items[i].id = id;
    strcpy(shop->items[i].name, name);
    shop->items[i].quantity = quantity;
    shop->items[i].price = price;
}

void remove_item(Shop* shop, int id) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (shop->items[i].id == id) {
            shop->items[i].id = 0;
            shop->items[i].name[0] = '\0';
            shop->items[i].quantity = 0;
            shop->items[i].price = 0;
        }
    }
}

void display_shop(Shop* shop) {
    printf("Welcome to %s!\n", shop->name);
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (shop->items[i].id!= 0) {
            printf("%d. %s - %d in stock - %d gold each\n", i+1, shop->items[i].name, shop->items[i].quantity, shop->items[i].price);
        }
    }
}

int main() {
    Shop shop;
    init_shop(&shop);

    int choice;
    while (1) {
        display_shop(&shop);
        printf("What would you like to do?\n");
        printf("1. Add item\n");
        printf("2. Remove item\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Add item
                int id;
                char name[50];
                int quantity;
                int price;
                printf("Enter item ID: ");
                scanf("%d", &id);
                printf("Enter item name: ");
                scanf("%s", name);
                printf("Enter item quantity: ");
                scanf("%d", &quantity);
                printf("Enter item price: ");
                scanf("%d", &price);
                add_item(&shop, id, name, quantity, price);
                break;
            case 2:
                // Remove item
                int remove_id;
                printf("Enter item ID to remove: ");
                scanf("%d", &remove_id);
                remove_item(&shop, remove_id);
                break;
            case 3:
                // Quit
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}