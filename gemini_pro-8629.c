//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Structure to store item details
typedef struct {
    char name[50];
    float price;
    int quantity;
} Item;

// Function to add an item to the bill
void addItem(Item *bill, int *numItems, char *itemName, float itemPrice, int itemQuantity) {
    strcpy(bill[*numItems].name, itemName);
    bill[*numItems].price = itemPrice;
    bill[*numItems].quantity = itemQuantity;
    (*numItems)++;
}

// Function to calculate the total bill amount
float calculateTotal(Item *bill, int numItems) {
    float total = 0;
    for (int i = 0; i < numItems; i++) {
        total += bill[i].price * bill[i].quantity;
    }
    return total;
}

// Function to print the bill
void printBill(Item *bill, int numItems) {
    printf("------------------------------------------------\n");
    printf("Item\t\t\t\tPrice\t\tQuantity\t\tTotal\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s\t\t\t\t%.2f\t\t%d\t\t%.2f\n", bill[i].name, bill[i].price, bill[i].quantity, bill[i].price * bill[i].quantity);
    }
    printf("------------------------------------------------\n");
    printf("Total: %.2f\n", calculateTotal(bill, numItems));
}

// Main function
int main() {
    // Create an array to store the items in the bill
    Item bill[100];

    // Initialize the number of items in the bill to 0
    int numItems = 0;

    // Add items to the bill
    addItem(bill, &numItems, "Coffee", 2.50, 2);
    addItem(bill, &numItems, "Tea", 1.50, 1);
    addItem(bill, &numItems, "Sandwich", 5.00, 1);
    addItem(bill, &numItems, "Salad", 4.00, 1);

    // Print the bill
    printBill(bill, numItems);

    return 0;
}