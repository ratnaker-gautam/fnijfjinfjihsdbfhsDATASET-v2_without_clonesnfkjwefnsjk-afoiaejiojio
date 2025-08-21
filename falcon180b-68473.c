//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct {
    char name[20];
    float price;
} Item;

// Define the structure of an order
typedef struct {
    int num_items;
    Item items[MAX_ITEMS];
} Order;

// Function to add an item to an order
void add_item(Order* order, char* name, float price) {
    if (order->num_items < MAX_ITEMS) {
        strcpy(order->items[order->num_items].name, name);
        order->items[order->num_items].price = price;
        order->num_items++;
    } else {
        printf("Cannot add more items to the order.\n");
    }
}

// Function to calculate the total cost of an order
float calculate_total(Order* order) {
    float total = 0;
    for (int i = 0; i < order->num_items; i++) {
        total += order->items[i].price;
    }
    return total;
}

// Function to print an order
void print_order(Order* order) {
    printf("Order:\n");
    for (int i = 0; i < order->num_items; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
    }
    printf("Total cost: $%.2f\n", calculate_total(order));
}

// Function to simulate a cafe billing system
void cafe_billing_system() {
    Order order;
    int choice;
    do {
        printf("Welcome to the cafe billing system!\n");
        printf("Please select an option:\n");
        printf("1. Add item to order\n");
        printf("2. Print order\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char name[20];
                float price;
                printf("Enter the name of the item: ");
                scanf("%s", name);
                printf("Enter the price of the item: $");
                scanf("%f", &price);
                add_item(&order, name, price);
                break;
            case 2:
                print_order(&order);
                break;
            case 3:
                printf("Thank you for using our cafe billing system!\n");
                break;
            default:
                printf("Invalid option.\n");
        }
    } while (choice!= 3);
}

int main() {
    cafe_billing_system();
    return 0;
}