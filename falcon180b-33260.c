//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a menu item
typedef struct {
    char name[50];
    float price;
} MenuItem;

// Define the structure of an order
typedef struct {
    int itemCount;
    MenuItem items[10];
} Order;

// Function to add a menu item to an order
void addItem(Order* order) {
    printf("Enter the name of the item: ");
    scanf("%s", order->items[order->itemCount].name);
    printf("Enter the price of the item: ");
    scanf("%f", &order->items[order->itemCount].price);
    order->itemCount++;
}

// Function to display the details of an order
void displayOrder(Order order) {
    printf("Order details:\n");
    printf("-----------------\n");
    printf("Item count: %d\n", order.itemCount);
    for (int i = 0; i < order.itemCount; i++) {
        printf("Item %d:\n", i+1);
        printf("Name: %s\n", order.items[i].name);
        printf("Price: $%.2f\n\n", order.items[i].price);
    }
}

// Function to calculate the total price of an order
float calculateTotal(Order order) {
    float total = 0;
    for (int i = 0; i < order.itemCount; i++) {
        total += order.items[i].price;
    }
    return total;
}

// Main function
int main() {
    Order order;
    int choice;

    // Initialize the order
    order.itemCount = 0;

    // Main menu loop
    while (1) {
        printf("\n");
        printf("1. Add item\n");
        printf("2. Display order\n");
        printf("3. Calculate total\n");
        printf("4. Exit\n");
        printf("\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                addItem(&order);
                break;
            case 2:
                displayOrder(order);
                break;
            case 3:
                float total = calculateTotal(order);
                printf("Total price: $%.2f\n", total);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}