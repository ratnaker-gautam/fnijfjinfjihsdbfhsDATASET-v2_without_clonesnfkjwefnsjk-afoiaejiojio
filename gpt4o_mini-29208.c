//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_COFFEE_LENGTH 30
#define MAX_NAME_LENGTH 50

// Coffee menu
char *menu[] = {
    "Espresso",
    "Latte",
    "Cappuccino",
    "Mocha",
    "Americano",
    "Flat White",
    "Macchiato",
    "Ristretto",
    "Affogato",
    "Irish Coffee",
};

// Corresponding prices
float prices[] = {
    2.50,
    3.00,
    3.50,
    4.00,
    2.75,
    3.20,
    3.50,
    4.50,
    5.00,
    6.00,
};

// Struct to hold the order details
typedef struct {
    char name[MAX_NAME_LENGTH];
    int item_indices[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int total_items;
} Order;

// Displays the menu
void display_menu() {
    printf("\nWelcome to the Coffee Haven! ☕\n");
    printf("Here's what we have for you today:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i], prices[i]);
    }
}

// Initialize the order
void init_order(Order *order) {
    printf("What should we call you today, caffeine lover? ");
    fgets(order->name, MAX_NAME_LENGTH, stdin);
    order->name[strcspn(order->name, "\n")] = 0; // Remove the newline
    order->total_items = 0;
}

// Take order from the user
void take_order(Order *order) {
    int choice, quantity;
    while (1) {
        printf("\nWhat would you like to order (1-%d)? (0 to finish): ", MAX_ITEMS);
        scanf("%d", &choice);
        if (choice == 0) break;
        if (choice < 1 || choice > MAX_ITEMS) {
            printf("Oops! That's not on the menu. Please try again.\n");
            continue;
        }
        printf("How many of these 'liquid smiles' would you like? ");
        scanf("%d", &quantity);
        order->item_indices[order->total_items] = choice - 1; // Store the 0-indexed item
        order->quantities[order->total_items] = quantity;
        order->total_items++;
        printf("Yay! You added %d %s to your order.\n", quantity, menu[choice - 1]);
    }
}

// Calculate the total and print the bill
void print_receipt(Order *order) {
    float total = 0.0;
    printf("\n--- Here's Your Receipt, %s! ---\n", order->name);
    for (int i = 0; i < order->total_items; i++) {
        float item_total = prices[order->item_indices[i]] * order->quantities[i];
        printf("%d x %s - $%.2f\n", order->quantities[i], menu[order->item_indices[i]], item_total);
        total += item_total;
    }
    printf("-----------------------------------\n");
    printf("Total Amount Due: $%.2f\n", total);
    printf("Thank you for visiting Coffee Haven! ☕ Come back soon for more caffeine kicks!\n");
}

int main() {
    printf("Welcome to the Coffee Billing System!\n");
    printf("Let’s make your coffee dreams come true! 🎉\n");

    Order customer_order;
    init_order(&customer_order);
    display_menu();
    take_order(&customer_order);
    print_receipt(&customer_order);
    
    return 0;
}