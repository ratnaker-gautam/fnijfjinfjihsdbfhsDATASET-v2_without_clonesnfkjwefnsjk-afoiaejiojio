//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 50
#define MAX_CUSTOMERS 100

typedef struct {
    int id;
    char name[50];
    int age;
    float balance;
} Customer;

typedef struct {
    int id;
    char name[50];
    float price;
} Item;

Customer customers[MAX_CUSTOMERS];
Item items[MAX_ITEMS];

void generateCustomers() {
    srand(time(0));
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].id = i + 1;
        customers[i].age = rand() % 100;
        sprintf(customers[i].name, "Customer %d", customers[i].id);
        customers[i].balance = 100.0;
    }
}

void generateItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].id = i + 1;
        sprintf(items[i].name, "Item %d", items[i].id);
        items[i].price = rand() % 100;
    }
}

void displayMenu() {
    printf("\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%d. %s - $%.2f\n", items[i].id, items[i].name, items[i].price);
    }
}

void placeOrder(int customerId, int itemId, int quantity) {
    Customer* customer = &customers[customerId - 1];
    Item* item = &items[itemId - 1];

    if (quantity > 0 && customer->balance >= item->price * quantity) {
        customer->balance -= item->price * quantity;
        printf("\nOrder placed successfully!\n");
    } else {
        printf("\nInsufficient funds or invalid quantity.\n");
    }
}

int main() {
    generateCustomers();
    generateItems();

    int choice;
    do {
        system("clear");
        printf("\nWelcome to the Surreal Cafe!\n");
        printf("Please enter your choice:\n");
        printf("1. Place an order\n");
        printf("2. Check balance\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int customerId, itemId, quantity;
                printf("\nEnter customer ID: ");
                scanf("%d", &customerId);
                printf("Enter item ID: ");
                scanf("%d", &itemId);
                printf("Enter quantity: ");
                scanf("%d", &quantity);

                placeOrder(customerId, itemId, quantity);
                break;
            case 2:
                int balance;
                printf("\nEnter customer ID: ");
                scanf("%d", &balance);
                balance = customers[balance - 1].balance;
                printf("\nYour current balance is: $%.2f\n", balance);
                break;
            case 3:
                printf("\nThank you for visiting the Surreal Cafe!\n");
                break;
            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    } while (choice!= 3);

    return 0;
}