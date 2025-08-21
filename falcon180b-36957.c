//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50

typedef struct {
    char name[50];
    int id;
    float balance;
} Customer;

typedef struct {
    char name[50];
    float price;
} Item;

Customer customers[MAX_CUSTOMERS];
Item items[MAX_ITEMS];

int num_customers = 0;
int num_items = 0;

void add_customer() {
    printf("Enter customer name: ");
    scanf("%s", customers[num_customers].name);
    printf("Enter customer ID: ");
    scanf("%d", &customers[num_customers].id);
    customers[num_customers].balance = 0;
    num_customers++;
}

void add_item() {
    printf("Enter item name: ");
    scanf("%s", items[num_items].name);
    printf("Enter item price: ");
    scanf("%f", &items[num_items].price);
    num_items++;
}

void display_menu() {
    printf("\nWelcome to the cafe!\n");
    printf("1. Order\n");
    printf("2. Pay\n");
    printf("3. Exit\n");
}

int main() {
    system("clear"); // clear the console
    int choice;

    add_customer(); // add a default customer with ID 1
    add_item(); // add a default item with price 0

    do {
        display_menu();
        scanf("%d", &choice);

        switch(choice) {
            case 1: // order
                int item_id;
                printf("Enter item ID: ");
                scanf("%d", &item_id);
                float total = items[item_id].price;
                printf("Your total is $%.2f.\n", total);
                break;

            case 2: // pay
                int customer_id;
                printf("Enter customer ID: ");
                scanf("%d", &customer_id);
                Customer* customer = &customers[customer_id - 1]; // subtract 1 because IDs start at 1
                float balance = customer->balance;

                if(balance >= total) {
                    balance -= total;
                    printf("Payment successful!\n");
                } else {
                    printf("Insufficient balance.\n");
                }
                break;

            case 3: // exit
                printf("Thank you for visiting!\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while(1);

    return 0;
}