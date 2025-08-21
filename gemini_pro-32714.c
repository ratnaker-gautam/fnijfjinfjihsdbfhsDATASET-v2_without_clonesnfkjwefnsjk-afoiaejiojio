//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Item {
    int id;
    char name[50];
    float price;
    int quantity;
};

struct Order {
    int id;
    int table_number;
    struct Item items[10];
    int num_items;
    float total;
};

void add_item(struct Order *order, struct Item *item) {
    order->items[order->num_items++] = *item;
}

void print_order(struct Order *order) {
    printf("Order ID: %d\n", order->id);
    printf("Table Number: %d\n", order->table_number);
    printf("Items:\n");
    for (int i = 0; i < order->num_items; i++) {
        printf("%d %s %.2f %d\n", order->items[i].id, order->items[i].name, order->items[i].price, order->items[i].quantity);
    }
    printf("Total: %.2f\n", order->total);
}

int main() {
    struct Item items[] = {
        {1, "Coffee", 2.50, 0},
        {2, "Tea", 2.00, 0},
        {3, "Cake", 3.00, 0},
        {4, "Sandwich", 4.00, 0}
    };

    struct Order order = {1, 1, {{0}, 0, 0.0}, 0, 0.0};

    int choice;
    do {
        printf("1. Add Item\n2. Print Order\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int item_id;
                int quantity;
                printf("Enter item ID: ");
                scanf("%d", &item_id);
                printf("Enter quantity: ");
                scanf("%d", &quantity);

                struct Item *item = &items[item_id - 1];
                item->quantity = quantity;
                add_item(&order, item);
                break;
            case 2:
                print_order(&order);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 3);

    return 0;
}