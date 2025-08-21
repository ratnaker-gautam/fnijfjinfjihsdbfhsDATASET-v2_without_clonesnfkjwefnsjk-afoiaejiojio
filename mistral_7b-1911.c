//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#define MAX_ITEMS 10

typedef struct {
    char name[50];
    float price;
} Item;

Item items[MAX_ITEMS] = {
    {"Cappuccino", 3.5},
    {"Latte", 4.0},
    {"Espresso", 2.5},
    {"Americano", 3.0},
    {"Mocha", 3.8},
    {"Tea", 2.2},
    {"Coke", 1.5},
    {"Soda", 1.3},
    {"Juice", 2.8},
    {"Water", 1.0}
};

void displayMenu() {
    int i;
    printf("\n----- MENU -----");
    for (i = 0; i < MAX_ITEMS; i++) {
        printf("\n%s - %.2f", items[i].name, items[i].price);
    }
    printf("\n------------------");
}

void takeOrder(Item *order, int *quantity) {
    char name[50];
    int index;

    printf("\nEnter the name of the item: ");
    scanf("%s", name);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(name, items[i].name) == 0) {
            index = i;
            break;
        }
    }

    printf("Enter the quantity: ");
    scanf("%d", quantity);

    *order = items[index];
}

void printOrder(Item order, int quantity) {
    printf("\nOrder Details:");
    printf("\nName: %s", order.name);
    printf("\nPrice: %.2f", order.price);
    printf("\nQuantity: %d", quantity);
    printf("\nTotal Price: %.2f", order.price * quantity);
}

int main() {
    int quantity, totalBill = 0;
    Item order;

    displayMenu();

    while (1) {
        printf("\nDo you want to place an order? (y/n): ");
        char answer;
        scanf(" %c", &answer);

        if (answer == 'n') {
            break;
        }

        takeOrder(&order, &quantity);
        totalBill += order.price * quantity;
        printOrder(order, quantity);
    }

    printf("\n------------------");
    printf("\nTotal Bill: %.2f", totalBill);

    return 0;
}