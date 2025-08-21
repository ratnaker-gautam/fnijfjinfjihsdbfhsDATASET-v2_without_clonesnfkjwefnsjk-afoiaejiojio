//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 100

typedef struct {
    char name[50];
    int age;
    int table_number;
    int order_count;
    int total_cost;
} Customer;

typedef struct {
    char name[50];
    int cost;
} MenuItem;

typedef struct {
    int total_cost;
    Customer customer;
    MenuItem items[MAX_ITEMS];
    int item_count;
} Bill;

int main() {
    int num_customers, num_items, i, j, choice;
    Customer customers[MAX_CUSTOMERS];
    MenuItem menu_items[MAX_ITEMS];
    Bill bills[MAX_CUSTOMERS];

    printf("Welcome to the Cafe Billing System!\n");
    printf("Enter the number of customers: ");
    scanf("%d", &num_customers);

    for (i = 0; i < num_customers; i++) {
        printf("Customer %d details:\n", i+1);
        printf("Name: ");
        scanf("%s", customers[i].name);
        printf("Age: ");
        scanf("%d", &customers[i].age);
        printf("Table number: ");
        scanf("%d", &customers[i].table_number);
    }

    printf("Enter the number of items in the menu: ");
    scanf("%d", &num_items);

    for (i = 0; i < num_items; i++) {
        printf("Item %d details:\n", i+1);
        printf("Name: ");
        scanf("%s", menu_items[i].name);
        printf("Cost: ");
        scanf("%d", &menu_items[i].cost);
    }

    int max_customers = num_customers;

    while (max_customers > 0) {
        printf("Enter the customer number to generate the bill: ");
        scanf("%d", &choice);
        if (choice >= 1 && choice <= num_customers) {
            bills[choice-1].customer = customers[choice-1];
            bills[choice-1].total_cost = 0;
            bills[choice-1].item_count = 0;
            printf("Customer %s's bill:\n", bills[choice-1].customer.name);
            do {
                printf("Enter the item number to add to the bill: ");
                scanf("%d", &j);
                if (j >= 1 && j <= num_items) {
                    bills[choice-1].items[bills[choice-1].item_count++] = menu_items[j-1];
                    bills[choice-1].total_cost += menu_items[j-1].cost;
                    printf("Item %s added to the bill. Cost: %d\n", bills[choice-1].items[bills[choice-1].item_count-1].name, bills[choice-1].items[bills[choice-1].item_count-1].cost);
                } else {
                    printf("Invalid item number.\n");
                }
            } while (bills[choice-1].item_count < MAX_ITEMS);
        } else {
            printf("Invalid customer number.\n");
        }
        max_customers--;
    }

    return 0;
}