//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

struct item {
    char name[50];
    float price;
};

void add_item(struct item items[], int count, char name[], float price) {
    if (count >= MAX_ITEMS) {
        printf("Sorry, the maximum number of items has been reached.\n");
        return;
    }

    strcpy(items[count].name, name);
    items[count].price = price;
    count++;
}

void display_items(struct item items[], int count) {
    printf("Items:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - $%.2f\n", items[i].name, items[i].price);
    }
}

void calculate_total(struct item items[], int count) {
    float total = 0;
    for (int i = 0; i < count; i++) {
        total += items[i].price;
    }
    printf("Total: $%.2f\n", total);
}

int main() {
    struct item items[MAX_ITEMS];
    int count = 0;

    add_item(items, count, "Coffee", 3.50);
    add_item(items, count, "Latte", 4.25);
    add_item(items, count, "Cappuccino", 4.75);

    display_items(items, count);

    calculate_total(items, count);

    return 0;
}