//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 100

typedef struct {
    char name[50];
    int customer_id;
    float balance;
} Customer;

typedef struct {
    char name[50];
    float price;
} Item;

typedef struct {
    Customer customers[MAX_CUSTOMERS];
    Item items[MAX_ITEMS];
    int num_customers;
    int num_items;
} Cafe;

void init_cafe(Cafe* cafe) {
    cafe->num_customers = 0;
    cafe->num_items = 0;
}

int add_customer(Cafe* cafe, char* name) {
    Customer* new_customer = &cafe->customers[cafe->num_customers];
    strcpy(new_customer->name, name);
    new_customer->customer_id = cafe->num_customers + 1;
    new_customer->balance = 0.0;
    cafe->num_customers++;
    return new_customer->customer_id;
}

int add_item(Cafe* cafe, char* name, float price) {
    Item* new_item = &cafe->items[cafe->num_items];
    strcpy(new_item->name, name);
    new_item->price = price;
    cafe->num_items++;
    return new_item->name;
}

void print_menu(Cafe* cafe) {
    printf("Menu:\n");
    for (int i = 0; i < cafe->num_items; i++) {
        printf("%d. %s - $%.2f\n", i+1, cafe->items[i].name, cafe->items[i].price);
    }
}

int main() {
    Cafe cafe;
    init_cafe(&cafe);

    int choice;
    while (1) {
        printf("Welcome to the Cafe Billing System\n");
        printf("1. Add customer\n");
        printf("2. Add item\n");
        printf("3. View menu\n");
        printf("4. Place order\n");
        printf("5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[50];
                printf("Enter customer name: ");
                scanf("%s", name);
                int customer_id = add_customer(&cafe, name);
                printf("Customer added with ID %d\n", customer_id);
                break;
            case 2:
                char item_name[50];
                float price;
                printf("Enter item name: ");
                scanf("%s", item_name);
                printf("Enter item price: $");
                scanf("%f", &price);
                int item_id = add_item(&cafe, item_name, price);
                printf("Item added with ID %s\n", item_id);
                break;
            case 3:
                print_menu(&cafe);
                break;
            case 4:
                int customer_id_str;
                printf("Enter customer ID: ");
                scanf("%d", &customer_id_str);
                Customer* customer = &cafe.customers[customer_id_str - 1];
                int item_id_str;
                printf("Enter item ID: ");
                scanf("%d", &item_id_str);
                Item* item = &cafe.items[item_id_str - 1];
                float total_price = item->price;
                customer->balance -= total_price;
                printf("Order placed for %s by customer %s - $%.2f\n", item->name, customer->name, total_price);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}