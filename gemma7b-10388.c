//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 10

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct Customer {
    char name[50];
    int loyalty_points;
    float credit_score;
} Customer;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];

void display_menu() {
    printf("------------------------------------------------------------------------\n");
    printf("           Welcome to the C Medical Store Management System!\n");
    printf("------------------------------------------------------------------------\n");
    printf("1. View Items\n");
    printf("2. Add Item\n");
    printf("3. Update Item\n");
    printf("4. Delete Item\n");
    printf("5. View Customers\n");
    printf("6. Add Customer\n");
    printf("7. Update Customer\n");
    printf("8. Delete Customer\n");
    printf("9. Exit\n");
    printf("Enter your choice: ");
}

void main() {
    int choice;

    while (1) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_items();
                break;
            case 2:
                add_item();
                break;
            case 3:
                update_item();
                break;
            case 4:
                delete_item();
                break;
            case 5:
                display_customers();
                break;
            case 6:
                add_customer();
                break;
            case 7:
                update_customer();
                break;
            case 8:
                delete_customer();
                break;
            case 9:
                exit(0);
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
    }
}

void display_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void add_item() {
    Item new_item;

    printf("Enter item name: ");
    scanf("%s", new_item.name);

    printf("Enter item quantity: ");
    scanf("%d", &new_item.quantity);

    printf("Enter item price: ");
    scanf("%f", &new_item.price);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity == 0) {
            items[i] = new_item;
            break;
        }
    }
}

void update_item() {
    char item_name[50];

    printf("Enter item name: ");
    scanf("%s", item_name);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, item_name) == 0) {
            printf("Enter new item quantity: ");
            scanf("%d", &items[i].quantity);

            printf("Enter new item price: ");
            scanf("%f", &items[i].price);

            break;
        }
    }
}

void delete_item() {
    char item_name[50];

    printf("Enter item name: ");
    scanf("%s", item_name);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, item_name) == 0) {
            items[i].quantity = 0;
            break;
        }
    }
}

void display_customers() {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        printf("%s - %d - %.2f\n", customers[i].name, customers[i].loyalty_points, customers[i].credit_score);
    }
}

void add_customer() {
    Customer new_customer;

    printf("Enter customer name: ");
    scanf("%s", new_customer.name);

    printf("Enter customer loyalty points: ");
    scanf("%d", &new_customer.loyalty_points);

    printf("Enter customer credit score: ");
    scanf("%f", &new_customer.credit_score);

    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].loyalty_points == 0) {
            customers[i] = new_customer;
            break;
        }
    }
}

void update_customer() {
    char customer_name[50];

    printf("Enter customer name: ");
    scanf("%s", customer_name);

    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (strcmp(customers[i].name, customer_name) == 0) {
            printf("Enter new customer loyalty points: ");
            scanf("%d", &customers[i].loyalty_points);

            printf("Enter new customer credit score: ");
            scanf("%f", &customers[i].credit_score);

            break;
        }
    }
}

void delete_customer() {
    char customer_name[50];

    printf("Enter customer name: ");
    scanf("%s", customer_name);

    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (strcmp(customers[i].name, customer_name) == 0) {
            customers[i].loyalty_points = 0;
            customers[i].credit_score = 0;
            break;
        }
    }
}