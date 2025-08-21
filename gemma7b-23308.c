//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct Item {
    char name[50];
    float price;
    int quantity;
} Item;

// Create an array of items
Item items[MAX_ITEMS];

// Function to add an item to the array
void addItem(char name, float price, int quantity) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].price = price;
    items[i].quantity = quantity;
}

// Function to calculate the total cost of an order
float calculateTotalCost() {
    int i = 0;
    float totalCost = 0.0;
    for (; items[i].name[0] != '\0'; i++) {
        totalCost += items[i].price * items[i].quantity;
    }
    return totalCost;
}

// Function to print the bill
void printBill() {
    int i = 0;
    printf("----------------------------------------------------\n");
    printf("Item Name\t\tPrice\t\tQuantity\t\tTotal Cost\n");
    printf("----------------------------------------------------\n");
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s\t\t%.2f\t\t%d\t\t%.2f\n", items[i].name, items[i].price, items[i].quantity, items[i].price * items[i].quantity);
    }
    printf("----------------------------------------------------\n");
    printf("Total Cost:\t\t\t\t%.2f\n", calculateTotalCost());
    printf("----------------------------------------------------\n");
}

int main() {
    addItem("Coffee", 2.50, 2);
    addItem("Tea", 3.00, 1);
    addItem("Juice", 4.00, 3);
    addItem("Smoothie", 5.00, 0);

    printBill();

    return 0;
}