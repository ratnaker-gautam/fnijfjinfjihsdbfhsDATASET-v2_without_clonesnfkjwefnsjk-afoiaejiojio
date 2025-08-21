//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} item_t;

int num_items = 0;
item_t items[MAX_ITEMS];

void add_item(char *name, int quantity) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: cannot add more items\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items].quantity = quantity;

    num_items++;
}

void remove_item(char *name) {
    int i;

    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            num_items--;

            for (int j = i; j < num_items; j++) {
                items[j] = items[j + 1];
            }

            break;
        }
    }
}

void update_item(char *name, int quantity) {
    int i;

    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            break;
        }
    }
}

void display_items() {
    int i;

    for (i = 0; i < num_items; i++) {
        printf("%s - %d\n", items[i].name, items[i].quantity);
    }
}

int main(int argc, char *argv[]) {
    add_item("apple", 10);
    add_item("banana", 20);
    add_item("cherry", 30);

    display_items();

    remove_item("banana");

    display_items();

    update_item("apple", 15);

    display_items();

    return 0;
}