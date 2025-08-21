//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char name[50];
    int age;
    char gender[10];
    int order_count;
    float total_spent;
    time_t last_visit;
} Customer;

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[100];
    int num_items;
} Menu;

void init_customer(Customer* customer) {
    customer->order_count = 0;
    customer->total_spent = 0;
    time(&customer->last_visit);
}

void add_item(Menu* menu, char* name, float price) {
    if (menu->num_items >= 100) {
        printf("Menu is full!\n");
        return;
    }
    strcpy(menu->items[menu->num_items].name, name);
    menu->items[menu->num_items].price = price;
    menu->num_items++;
}

void print_menu(Menu* menu) {
    printf("Menu:\n");
    for (int i = 0; i < menu->num_items; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu->items[i].name, menu->items[i].price);
    }
}

int main() {
    Customer customer;
    init_customer(&customer);

    Menu menu;
    add_item(&menu, "Coffee", 3.50);
    add_item(&menu, "Tea", 2.50);
    add_item(&menu, "Cake", 4.50);

    int choice;
    while (1) {
        printf("Welcome back, %s! Last visit: %s", customer.name, ctime(&customer.last_visit));
        printf("\nWhat would you like to order?\n");
        print_menu(&menu);
        scanf("%d", &choice);

        if (choice < 1 || choice > menu.num_items) {
            printf("Invalid choice.\n");
            continue;
        }

        customer.order_count++;
        customer.total_spent += menu.items[choice-1].price;

        printf("\nYou ordered %s for $%.2f.\n", menu.items[choice-1].name, menu.items[choice-1].price);
        printf("Your total spending is now $%.2f.\n", customer.total_spent);
        printf("Thank you for your purchase!\n\n");
    }

    return 0;
}