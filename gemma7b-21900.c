//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a bill item
typedef struct BillItem {
    char name[20];
    int quantity;
    double price;
} BillItem;

// Define the function to calculate the total cost of a bill
double calculateTotalCost(BillItem *items, int numItems) {
    double totalCost = 0.0;
    for (int i = 0; i < numItems; i++) {
        totalCost += items[i].quantity * items[i].price;
    }
    return totalCost;
}

// Define the function to print the bill
void printBill(BillItem *items, int numItems) {
    printf("------------------------------------------------------------------------\n");
    printf("                   Coffee Shop Billing System\n");
    printf("------------------------------------------------------------------------\n");
    printf("Item\t\tQuantity\t\tPrice\t\tTotal Cost\n");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s\t\t%d\t\t%.2lf\t\t%.2lf\n", items[i].name, items[i].quantity, items[i].price, items[i].quantity * items[i].price);
    }
    printf("------------------------------------------------------------------------\n");
    printf("Total Cost:\t\t\t\t%.2lf\n", calculateTotalCost(items, numItems));
    printf("------------------------------------------------------------------------\n");
}

int main() {
    // Create an array of bill items
    BillItem items[] = {
        {"Cappuccino", 2, 3.50},
        {"Latte", 1, 2.50},
        {"Americano", 1, 2.00}
    };

    // Calculate the total cost of the bill
    double totalCost = calculateTotalCost(items, 3);

    // Print the bill
    printBill(items, 3);

    // Print the total cost
    printf("Total Cost: %.2lf\n", totalCost);

    return 0;
}