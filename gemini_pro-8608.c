//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: genious
#include <stdio.h>
#include <stdlib.h>

// Structure to store item details
typedef struct Item {
    char name[50];
    int price;
    int quantity;
    float total;
} Item;

// Structure to store bill details
typedef struct Bill {
    char customerName[50];
    char date[50];
    Item items[100];
    int numItems;
    float subTotal;
    float tax;
    float total;
} Bill;

// Function to create a new item
Item createItem(char *name, int price, int quantity) {
    Item item;
    strcpy(item.name, name);
    item.price = price;
    item.quantity = quantity;
    item.total = item.price * item.quantity;
    return item;
}

// Function to create a new bill
Bill createBill(char *customerName, char *date) {
    Bill bill;
    strcpy(bill.customerName, customerName);
    strcpy(bill.date, date);
    bill.numItems = 0;
    bill.subTotal = 0;
    bill.tax = 0;
    bill.total = 0;
    return bill;
}

// Function to add an item to a bill
void addItemToBill(Bill *bill, Item item) {
    bill->items[bill->numItems] = item;
    bill->numItems++;
    bill->subTotal += item.total;
    bill->tax = bill->subTotal * 0.1;
    bill->total = bill->subTotal + bill->tax;
}

// Function to print a bill
void printBill(Bill bill) {
    printf("====================================================================\n");
    printf("Cafe Billing System\n");
    printf("====================================================================\n");
    printf("Customer Name: %s\n", bill.customerName);
    printf("Date: %s\n", bill.date);
    printf("====================================================================\n");
    printf("Item Name\tPrice\tQuantity\tTotal\n");
    printf("---------------------------------------------------------------------\n");
    for (int i = 0; i < bill.numItems; i++) {
        printf("%s\t%d\t%d\t%.2f\n", bill.items[i].name, bill.items[i].price, bill.items[i].quantity, bill.items[i].total);
    }
    printf("---------------------------------------------------------------------\n");
    printf("Sub Total: %.2f\n", bill.subTotal);
    printf("Tax: %.2f\n", bill.tax);
    printf("Total: %.2f\n", bill.total);
    printf("====================================================================\n");
}

// Main function
int main() {
    // Create a new bill
    Bill bill = createBill("John Doe", "2023-03-08");

    // Add items to the bill
    addItemToBill(&bill, createItem("Coffee", 10, 2));
    addItemToBill(&bill, createItem("Tea", 15, 1));
    addItemToBill(&bill, createItem("Cake", 20, 1));

    // Print the bill
    printBill(bill);

    return 0;
}