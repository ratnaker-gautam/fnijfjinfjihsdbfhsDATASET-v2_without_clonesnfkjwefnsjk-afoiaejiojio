//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 1000

typedef struct {
    char name[50];
    int customer_id;
    int total_amount;
} Customer;

typedef struct {
    char name[50];
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    Customer customers[MAX_CUSTOMERS];
    int num_items;
    int num_customers;
} Cafe;

void create_customer(Cafe* cafe, char* name) {
    Customer* new_customer = &cafe->customers[cafe->num_customers++];
    strcpy(new_customer->name, name);
    new_customer->customer_id = cafe->num_customers - 1;
    new_customer->total_amount = 0;
}

int get_customer_id(Cafe* cafe, char* name) {
    for (int i = 0; i < cafe->num_customers; i++) {
        if (strcmp(cafe->customers[i].name, name) == 0) {
            return cafe->customers[i].customer_id;
        }
    }
    return -1;
}

void add_item(Cafe* cafe, char* name, float price) {
    Item* new_item = &cafe->items[cafe->num_items++];
    strcpy(new_item->name, name);
    new_item->price = price;
}

int main() {
    Cafe cafe;
    cafe.num_items = 0;
    cafe.num_customers = 0;

    add_item(&cafe, "Coffee", 3.50);
    add_item(&cafe, "Tea", 2.50);
    add_item(&cafe, "Cake", 5.00);

    create_customer(&cafe, "John");
    create_customer(&cafe, "Jane");

    int customer_id1 = get_customer_id(&cafe, "John");
    int customer_id2 = get_customer_id(&cafe, "Jane");

    printf("Customer ID for John: %d\n", customer_id1);
    printf("Customer ID for Jane: %d\n", customer_id2);

    return 0;
}