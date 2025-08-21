//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ADDRESS 50
#define MAX_NAME 50

typedef struct {
    char name[MAX_NAME];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    char customer_name[MAX_NAME];
    char customer_address[MAX_ADDRESS];
    MenuItem items[MAX_ITEMS];
    int item_count;
} Order;

void display_menu(MenuItem menu[], int size) {
    printf("\n~~~ The Enchanted Cafe ~~~\n");
    printf("Here be the wondrous edibles offered to thee:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s - Price: %.2f gold coins\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("\n");
}

void take_order(MenuItem menu[], int size, Order *order) {
    printf("Enter the name of the noble patron: ");
    fgets(order->customer_name, MAX_NAME, stdin);
    order->customer_name[strcspn(order->customer_name, "\n")] = 0; // Remove newline

    printf("Enter the address of the noble patron: ");
    fgets(order->customer_address, MAX_ADDRESS, stdin);
    order->customer_address[strcspn(order->customer_address, "\n")] = 0; // Remove newline

    order->item_count = 0;
    int choice, quantity;

    do {
        display_menu(menu, size);
        printf("Select an item (1 to %d) or 0 to finish the order: ", size);
        scanf("%d", &choice);
        if (choice < 1 || choice > size) {
            if (choice != 0) {
                printf("Invalid choice. Choose again.\n");
            }
            continue;
        }

        printf("Enter the quantity for %s: ", menu[choice - 1].name);
        scanf("%d", &quantity);

        if (order->item_count < MAX_ITEMS) {
            order->items[order->item_count] = menu[choice - 1];
            order->items[order->item_count].quantity = quantity;
            order->item_count++;
            printf("Added %d of %s to the order.\n", quantity, menu[choice - 1].name);
        } else {
            printf("Thou hast reached the limit of items!\n");
        }
    } while (choice != 0);
}

void generate_bill(const Order *order) {
    float total = 0.0;
    printf("\n~~~ Bill for %s ~~~\n", order->customer_name);
    printf("Address: %s\n", order->customer_address);
    printf("Purchased Items:\n");

    for (int i = 0; i < order->item_count; i++) {
        float item_total = order->items[i].price * order->items[i].quantity;
        printf("- %s (Quantity: %d) - Subtotal: %.2f gold coins\n", 
               order->items[i].name, 
               order->items[i].quantity, 
               item_total);
        total += item_total;
    }
    
    printf("Total Amount Due: %.2f gold coins\n", total);
    printf("~~~ Thank you for your patronage! ~~~\n");
}

int main() {
    MenuItem menu[MAX_ITEMS] = {
        {"Roasted Chicken", 12.50},
        {"Herb Ale", 4.00},
        {"Spicy Dragon Wings", 8.50},
        {"Elven Salad", 6.00},
        {"Dwarven Bread", 3.00},
        {"Magic Mushroom Soup", 5.50},
        {"Golden Fish Fry", 10.00},
        {"Knight's Steak", 15.00},
        {"Wizard's Wine", 7.00},
        {"Charmed Cheese Platter", 9.00},
    };

    Order current_order;
    int continue_ordering = 1;

    while (continue_ordering) {
        take_order(menu, MAX_ITEMS, &current_order);
        generate_bill(&current_order);

        printf("Would the patron like to place another order? (1 for yes, 0 for no): ");
        scanf("%d", &continue_ordering);
        getchar(); // To consume the newline character left by scanf
    }

    printf("Farewell, noble patron!\n");
    return 0;
}