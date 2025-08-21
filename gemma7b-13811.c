//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    double price;
    double total_cost;
} Item;

int main() {
    Item items[MAX_NUM_ITEMS];
    int num_items = 0;
    double total_cost = 0.0;

    // Create a new item
    void create_item() {
        items[num_items].name[0] = '\0';
        items[num_items].quantity = 0;
        items[num_items].price = 0.0;
        num_items++;
    }

    // Add items to the planner
    void add_item() {
        create_item();
        printf("Enter item name: ");
        scanf("%s", items[num_items - 1].name);
        printf("Enter item quantity: ");
        scanf("%d", &items[num_items - 1].quantity);
        printf("Enter item price: ");
        scanf("%lf", &items[num_items - 1].price);
    }

    // Calculate total cost of items
    void calculate_total_cost() {
        for (int i = 0; i < num_items; i++) {
            items[i].total_cost = items[i].quantity * items[i].price;
            total_cost += items[i].total_cost;
        }
    }

    // Print total cost of items
    void print_total_cost() {
        printf("Total cost: $%.2lf\n", total_cost);
    }

    // Main loop
    while (1) {
        printf("1. Add item\n");
        printf("2. Print total cost\n");
        printf("Enter your choice: ");

        int choice = 0;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_item();
                break;
            case 2:
                calculate_total_cost();
                print_total_cost();
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }

        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}