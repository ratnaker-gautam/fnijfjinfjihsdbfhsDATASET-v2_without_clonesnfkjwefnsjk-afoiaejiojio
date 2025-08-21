//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEMS];

void add_item(char* name, float price, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
}

void print_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %.2f (Q: %d)\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

void calculate_total(int* total) {
    *total = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            *total += items[i].price * items[i].quantity;
        }
    }
}

void generate_bill() {
    int total = 0;
    calculate_total(&total);

    printf("-------------------\n");
    printf("C Cafe Billing System\n");
    printf("-------------------\n");
    printf("Items:\n");
    print_items();
    printf("\nTotal: %.2f\n", total);
    printf("\nThank you for your visit!\n");
}

int main() {
    add_item("Coffee", 5.0, 10);
    add_item("Tea", 3.0, 5);
    add_item("Juice", 4.0, 2);

    generate_bill();

    return 0;
}