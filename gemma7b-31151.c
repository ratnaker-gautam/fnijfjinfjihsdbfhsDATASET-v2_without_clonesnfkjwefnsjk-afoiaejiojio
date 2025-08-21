//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char* name, int quantity, float price) {
    for(int i = 0; i < MAX_ITEMS; i++) {
        if(items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: item limit reached.\n");
}

void displayItems() {
    for(int i = 0; i < MAX_ITEMS; i++) {
        if(items[i].name[0] != '\0') {
            printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int calculateTotal(int quantity, float price) {
    return quantity * price;
}

int main() {
    addItem("Coffee", 5, 2.5);
    addItem("Tea", 3, 3.0);
    addItem("Juice", 2, 2.0);

    displayItems();

    int total = calculateTotal(2, 2.5);

    printf("Total: %d\n", total);

    return 0;
}