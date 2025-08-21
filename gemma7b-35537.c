//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct item {
    char name[20];
    int quantity;
    float price;
} item_t;

item_t items[MAX_ITEMS];

void add_item(char* name, int quantity, float price) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void print_items() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void calculate_total(float* total) {
    int i = 0;
    *total = 0;
    for (; items[i].name[0] != '\0'; i++) {
        *total += items[i].quantity * items[i].price;
    }
}

int main() {
    add_item("Coffee", 5, 2.50);
    add_item("Tea", 3, 1.25);
    add_item("Juice", 2, 1.50);

    print_items();

    float total = 0;
    calculate_total(&total);

    printf("Total: $%.2f\n", total);

    return 0;
}