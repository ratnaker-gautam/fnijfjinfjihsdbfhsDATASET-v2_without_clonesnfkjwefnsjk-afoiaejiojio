//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[50];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    char customerName[50];
    MenuItem items[10];
    int numItems;
    float total;
} Bill;

void generateRandomName(char* name) {
    int i;
    char letters[3][26] = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z"};
    for (i = 0; i < 10; i++) {
        name[i] = letters[rand() % 3][rand() % 26];
    }
    name[11] = '\0';
}

void addItemToBill(Bill* bill, MenuItem item) {
    bill->items[bill->numItems] = item;
    bill->numItems++;
    bill->total += item.price * item.quantity;
}

void printBill(Bill bill) {
    printf("--------------- BILL --------------- \n");
    printf("Customer Name: %s \n", bill.customerName);
    printf("------------------------------------ \n");
    int i;
    for (i = 0; i < bill.numItems; i++) {
        printf("%s x %d = %f \n", bill.items[i].name, bill.items[i].quantity, bill.items[i].price * bill.items[i].quantity);
    }
    printf("------------------------------------ \n");
    printf("Total: %f \n", bill.total);
}

int main() {
    srand(time(NULL));

    MenuItem menu[5] = {
        {"Cappuccino", 2.5, 1},
        {"Latte", 3.0, 1},
        {"Mocha", 2.8, 1},
        {"Americano", 2.0, 1},
        {"Espresso", 1.5, 1}
    };

    Bill bill;
    generateRandomName(bill.customerName);

    while (1) {
        int choice;
        printf("\nMENU \n");
        for (int i = 0; i < 5; i++) {
            printf("%d. %s - %.2f \n", i + 1, menu[i].name, menu[i].price);
        }
        printf("0. Checkout \n");
        scanf("%d", &choice);

        if (choice > 0 && choice <= 5) {
            MenuItem newItem = menu[choice - 1];
            newItem.quantity = rand() % 5 + 1;
            addItemToBill(&bill, newItem);
        } else if (choice == 0) {
            printBill(bill);
            break;
        }
    }

    return 0;
}