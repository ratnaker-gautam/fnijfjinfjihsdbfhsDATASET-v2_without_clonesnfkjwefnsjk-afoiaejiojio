//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct {
    char name[50];
    char address[100];
    char phone[15];
    int bill;
    time_t timestamp;
} Customer;

void create_customer(Customer *customer) {
    printf("Enter customer name: ");
    scanf("%s", customer->name);

    printf("Enter customer address: ");
    scanf("%s", customer->address);

    printf("Enter customer phone number: ");
    scanf("%s", customer->phone);

    customer->bill = 0;
    customer->timestamp = time(NULL);

    printf("\nCustomer created successfully.\n");
}

void display_customer(Customer customer) {
    printf("\nCustomer details:\n");
    printf("Name: %s\n", customer.name);
    printf("Address: %s\n", customer.address);
    printf("Phone number: %s\n", customer.phone);
    printf("Bill amount: $%d\n", customer.bill);
    printf("Timestamp: %s\n", ctime(&customer.timestamp));
}

void add_item(Customer *customer, char *item, float price) {
    customer->bill += price;

    printf("\nItem added to bill:\n");
    printf("- %s: $%0.2f\n", item, price);
}

void print_bill(Customer customer) {
    printf("\nBill details:\n");
    printf("Total bill amount: $%0.2f\n", customer.bill);
}

int main() {
    Customer customer;
    char choice;

    do {
        printf("\nWelcome to the Cafe Billing System.\n");
        printf("Please choose an option:\n");
        printf("1. Create customer\n");
        printf("2. Display customer details\n");
        printf("3. Add item to bill\n");
        printf("4. Print bill\n");
        printf("5. Exit\n");

        scanf("%c", &choice);

        switch(choice) {
            case '1':
                create_customer(&customer);
                break;

            case '2':
                display_customer(customer);
                break;

            case '3':
                char item[50];
                float price;

                printf("Enter item name: ");
                scanf("%s", item);

                printf("Enter item price: ");
                scanf("%f", &price);

                add_item(&customer, item, price);
                break;

            case '4':
                print_bill(customer);
                break;

            case '5':
                printf("Thank you for using the Cafe Billing System.\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice!= '5');

    return 0;
}