//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int itemCode;
    char itemName[50];
    float price;
    int quantity;
} Item;

typedef struct {
    int billNo;
    char customerName[50];
    char date[11];
    Item items[100];
    int numItems;
    float totalAmount;
} Bill;

void addItem(Bill *bill, Item item) {
    bill->items[bill->numItems] = item;
    bill->numItems++;
    bill->totalAmount += item.price * item.quantity;
}

void printBill(Bill bill) {
    printf("Bill No: %d\n", bill.billNo);
    printf("Customer Name: %s\n", bill.customerName);
    printf("Date: %s\n\n", bill.date);

    printf("Items:\n");
    for (int i = 0; i < bill.numItems; i++) {
        printf("%d %s %.2f %d %.2f\n", bill.items[i].itemCode, bill.items[i].itemName, bill.items[i].price, bill.items[i].quantity, bill.items[i].price * bill.items[i].quantity);
    }

    printf("\nTotal Amount: %.2f\n", bill.totalAmount);
}

int main() {
    Bill bill;
    bill.billNo = 1;
    strcpy(bill.customerName, "John Doe");
    strcpy(bill.date, "2023-03-08");

    Item item1;
    item1.itemCode = 1;
    strcpy(item1.itemName, "Coffee");
    item1.price = 10.0;
    item1.quantity = 2;

    Item item2;
    item2.itemCode = 2;
    strcpy(item2.itemName, "Tea");
    item2.price = 5.0;
    item2.quantity = 1;

    addItem(&bill, item1);
    addItem(&bill, item2);

    printBill(bill);

    return 0;
}