//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_PRICE 9999

// Define the structure for each menu item
typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int price;
} MenuItem;

// Define the structure for the customer order
typedef struct {
    int numItems;
    MenuItem items[MAX_ITEMS];
} CustomerOrder;

// Function to print the menu
void printMenu(MenuItem menuItems[], int numItems) {
    printf("MENU:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s: %s - $%d\n", i+1, menuItems[i].name, menuItems[i].description, menuItems[i].price);
    }
}

// Function to get the customer order
void getOrder(CustomerOrder *order) {
    printf("Enter the number of items you want to order: ");
    scanf("%d", &order->numItems);
    for (int i = 0; i < order->numItems; i++) {
        printf("Enter the name of item %d: ", i+1);
        scanf("%s", order->items[i].name);
        printf("Enter the description of item %d: ", i+1);
        scanf("%s", order->items[i].description);
        printf("Enter the price of item %d: ", i+1);
        scanf("%d", &order->items[i].price);
    }
}

// Function to calculate the total price of the order
int calculateTotal(CustomerOrder order) {
    int total = 0;
    for (int i = 0; i < order.numItems; i++) {
        total += order.items[i].price;
    }
    return total;
}

// Function to print the customer order
void printOrder(CustomerOrder order) {
    printf("Order:\n");
    for (int i = 0; i < order.numItems; i++) {
        printf("%s: %s - $%d\n", order.items[i].name, order.items[i].description, order.items[i].price);
    }
    printf("Total: $%d\n", calculateTotal(order));
}

// Function to run the cafe billing system
void runCafe() {
    MenuItem menuItems[MAX_ITEMS];
    int numMenuItems = 0;

    // Define the menu items
    strcpy(menuItems[numMenuItems].name, "Coffee");
    strcpy(menuItems[numMenuItems].description, "A hot cup of coffee");
    menuItems[numMenuItems].price = 3;
    numMenuItems++;

    strcpy(menuItems[numMenuItems].name, "Tea");
    strcpy(menuItems[numMenuItems].description, "A hot cup of tea");
    menuItems[numMenuItems].price = 2;
    numMenuItems++;

    strcpy(menuItems[numMenuItems].name, "Cake");
    strcpy(menuItems[numMenuItems].description, "A slice of delicious cake");
    menuItems[numMenuItems].price = 5;
    numMenuItems++;

    CustomerOrder order;
    getOrder(&order);
    printOrder(order);
}

int main() {
    runCafe();
    return 0;
}