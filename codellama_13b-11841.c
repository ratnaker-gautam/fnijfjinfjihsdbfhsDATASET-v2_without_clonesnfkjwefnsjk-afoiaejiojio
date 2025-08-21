//Code Llama-13B DATASET v1.0 Category: Cafe Billing System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 100

struct item {
    char name[50];
    float price;
};

struct customer {
    char name[50];
    float balance;
    int items[MAX_ITEMS];
};

int main() {
    struct item menu[MAX_ITEMS] = {
        {"Coffee", 2.50},
        {"Tea", 2.00},
        {"Cappuccino", 3.50},
        {"Espresso", 3.00},
        {"Latte", 4.00},
        {"Mocha", 4.50}
    };

    struct customer customers[MAX_CUSTOMERS] = {
        {"John", 100.00, {0, 0, 0, 0, 0, 0}},
        {"Jane", 50.00, {0, 0, 0, 0, 0, 0}},
        {"Bob", 75.00, {0, 0, 0, 0, 0, 0}},
        {"Alice", 25.00, {0, 0, 0, 0, 0, 0}}
    };

    int n_items = sizeof(menu) / sizeof(menu[0]);
    int n_customers = sizeof(customers) / sizeof(customers[0]);

    int i, j;
    char choice;
    float total;

    printf("Welcome to the Cafe Billing System\n");
    printf("================================\n");

    for (i = 0; i < n_customers; i++) {
        printf("Customer %d: %s\n", i + 1, customers[i].name);
        printf("Balance: $%.2f\n", customers[i].balance);

        for (j = 0; j < n_items; j++) {
            printf(" %d) %s - $%.2f\n", j + 1, menu[j].name, menu[j].price);
        }

        printf("Enter the number of the item you want to purchase (q to quit): ");
        scanf("%c", &choice);

        if (choice == 'q') {
            break;
        }

        int item_num = choice - '0';

        if (item_num < 1 || item_num > n_items) {
            printf("Invalid item number. Please try again.\n");
            continue;
        }

        if (customers[i].balance < menu[item_num - 1].price) {
            printf("Insufficient balance. Please add more money.\n");
            continue;
        }

        customers[i].balance -= menu[item_num - 1].price;
        customers[i].items[item_num - 1]++;

        printf("Item purchased. Your balance is now $%.2f.\n", customers[i].balance);
    }

    printf("Billing Summary\n");
    printf("==============\n");

    for (i = 0; i < n_customers; i++) {
        printf("Customer %d: %s\n", i + 1, customers[i].name);
        printf("Balance: $%.2f\n", customers[i].balance);

        total = 0;
        for (j = 0; j < n_items; j++) {
            if (customers[i].items[j] > 0) {
                total += customers[i].items[j] * menu[j].price;
            }
        }

        printf("Total spent: $%.2f\n", total);
    }

    return 0;
}