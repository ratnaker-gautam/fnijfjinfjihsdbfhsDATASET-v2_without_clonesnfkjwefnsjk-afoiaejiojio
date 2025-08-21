//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char price[MAX_PRICE_LENGTH];
} item;

void add_item(item *items, int num_items, char *name, char *price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: too many items.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    strcpy(items[num_items].price, price);

    num_items++;
}

void remove_item(item *items, int *num_items, int index) {
    if (index < 0 || index >= *num_items) {
        printf("Error: invalid item index.\n");
        return;
    }

    *num_items -= 1;
    for (int i = index; i < *num_items; i++) {
        items[i] = items[i+1];
    }
}

void edit_item(item *items, int num_items, int index, char *name, char *price) {
    if (index < 0 || index >= num_items) {
        printf("Error: invalid item index.\n");
        return;
    }

    strcpy(items[index].name, name);
    strcpy(items[index].price, price);
}

void print_items(item *items, int num_items) {
    printf("Name\tPrice\n");

    for (int i = 0; i < num_items; i++) {
        printf("%s\t%s\n", items[i].name, items[i].price);
    }
}

int main() {
    item items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Laptop", "1000");
    add_item(items, num_items, "Phone", "500");
    add_item(items, num_items, "Tablet", "800");

    print_items(items, num_items);

    remove_item(items, &num_items, 1);

    print_items(items, num_items);

    edit_item(items, num_items, 0, "Macbook", "1500");

    print_items(items, num_items);

    return 0;
}