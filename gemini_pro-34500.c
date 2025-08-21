//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: active
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

int main() {
    // Initialize the cafe's menu
    Item menu[] = {
        {"Coffee", 20, 1.50},
        {"Tea", 15, 1.25},
        {"Pastry", 10, 2.00},
        {"Sandwich", 5, 3.50},
        {"Salad", 3, 4.00}
    };

    // Get the number of items ordered
    int num_items;
    printf("How many items would you like to order? ");
    scanf("%d", &num_items);

    // Get the details of each item ordered
    Item order[num_items];
    for (int i = 0; i < num_items; i++) {
        printf("Enter the item name: ");
        scanf("%s", order[i].name);

        printf("Enter the quantity: ");
        scanf("%d", &order[i].quantity);

        // Find the price of the item in the menu
        int found = 0;
        for (int j = 0; j < sizeof(menu) / sizeof(Item); j++) {
            if (strcmp(order[i].name, menu[j].name) == 0) {
                order[i].price = menu[j].price;
                found = 1;
                break;
            }
        }

        // If the item was not found in the menu, display an error message
        if (!found) {
            printf("Invalid item name. Please enter a valid item name.\n");
            i--;
        }
    }

    // Calculate the total bill amount
    float total_bill = 0.0;
    for (int i = 0; i < num_items; i++) {
        total_bill += order[i].quantity * order[i].price;
    }

    // Display the bill
    printf("\nYour bill:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d %s %.2f\n", order[i].quantity, order[i].name, order[i].quantity * order[i].price);
    }
    printf("Total: %.2f\n", total_bill);

    return 0;
}