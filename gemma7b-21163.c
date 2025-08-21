//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void add_item(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name == NULL) {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: Item limit exceeded.\n");
}

void print_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name) {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int calculate_total(int quantity) {
    int total = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, "Coffee") == 0) {
            total += items[i].quantity * quantity;
        }
    }
    return total;
}

void generate_bill() {
    int total_quantity = calculate_total(1);
    printf("Total Quantity: %d\n", total_quantity);
    printf("Total Cost: $%.2f\n", total_quantity * items[0].price);
    printf("Thank you for your order.\n");
}

int main() {
    add_item("Coffee", 10, 2.50);
    add_item("Tea", 5, 1.50);
    add_item("Juice", 2, 1.25);

    print_items();

    generate_bill();

    return 0;
}