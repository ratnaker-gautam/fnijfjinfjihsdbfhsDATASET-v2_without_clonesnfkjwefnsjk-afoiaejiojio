//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} item;

item items[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, int quantity, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Cannot add more items.\n");
        return;
    }

    strncpy(items[num_items].name, name, MAX_NAME_LENGTH);
    items[num_items].quantity = quantity;
    items[num_items].price = price;

    num_items++;
}

void print_items() {
    printf("Name\tQuantity\tPrice\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%d\t%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void update_item(int index, char *name, int quantity, float price) {
    if (index >= num_items || index < 0) {
        printf("Error: Invalid item index.\n");
        return;
    }

    strncpy(items[index].name, name, MAX_NAME_LENGTH);
    items[index].quantity = quantity;
    items[index].price = price;
}

void remove_item(int index) {
    if (index >= num_items || index < 0) {
        printf("Error: Invalid item index.\n");
        return;
    }

    num_items--;
    for (int i = index; i < num_items; i++) {
        items[i] = items[i + 1];
    }
}

int main() {
    add_item("Aspirin", 50, 0.50);
    add_item("Ibuprofen", 100, 0.75);
    add_item("Band-Aid", 25, 1.25);

    print_items();

    update_item(1, "Ibuprofen", 75, 0.80);

    print_items();

    remove_item(2);

    print_items();

    return 0;
}