//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    double price;
} Item;

void add_item(Item* inventory, int count, char* name, char* description, int quantity, double price)
{
    if (count >= MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strcpy(inventory[count].name, name);
    strcpy(inventory[count].description, description);
    inventory[count].quantity = quantity;
    inventory[count].price = price;

    printf("Item added successfully.\n");
}

void remove_item(Item* inventory, int count, char* name)
{
    if (count >= MAX_ITEMS) {
        printf("Error: Inventory is empty.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            printf("Item removed successfully.\n");
            memmove(&inventory[i], &inventory[i+1], sizeof(Item) * (count - i - 1));
            count--;
            return;
        }
    }

    printf("Item not found.\n");
}

void display_inventory(Item* inventory, int count)
{
    if (count == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    printf("Name\tDescription\tQuantity\tPrice\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%s\t%d\t$%.2f\n", inventory[i].name, inventory[i].description, inventory[i].quantity, inventory[i].price);
    }
}

int main()
{
    Item inventory[MAX_ITEMS];
    int count = 0;

    add_item(inventory, count, "Apple", "Red and juicy", 10, 0.50);
    add_item(inventory, count, "Banana", "Yellow and sweet", 5, 0.25);
    display_inventory(inventory, count);

    remove_item(inventory, count, "Banana");
    display_inventory(inventory, count);

    return 0;
}