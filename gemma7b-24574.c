//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ORDERS 10

typedef struct Order {
    char name[20];
    char item[20];
    int quantity;
    float price;
} Order;

Order orders[MAX_ORDERS];

void addOrder(char* name, char* item, int quantity, float price) {
    for (int i = 0; i < MAX_ORDERS; i++) {
        if (orders[i].name[0] == '\0') {
            strcpy(orders[i].name, name);
            strcpy(orders[i].item, item);
            orders[i].quantity = quantity;
            orders[i].price = price;
            return;
        }
    }

    printf("Error: Order limit exceeded.\n");
}

void calculateTotal(int* total) {
    *total = 0;
    for (int i = 0; i < MAX_ORDERS; i++) {
        *total += orders[i].quantity * orders[i].price;
    }
}

void printOrder(int index) {
    printf("Name: %s\n", orders[index].name);
    printf("Item: %s\n", orders[index].item);
    printf("Quantity: %d\n", orders[index].quantity);
    printf("Price: %.2f\n", orders[index].price);
}

int main() {
    int total = 0;

    addOrder("John Doe", "Coffee", 2, 3.50);
    addOrder("Jane Doe", "Tea", 1, 2.00);
    addOrder("Peter Pan", "Juice", 3, 1.50);

    calculateTotal(&total);

    printf("Total: %.2f\n", total);

    printOrder(1);

    return 0;
}