//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct item {
    int id;
    char *name;
    int quantity;
    float price;
} item;

typedef struct node {
    item data;
    struct node *next;
} node;

typedef struct inventory {
    node *head;
    node *tail;
    int size;
} inventory;

inventory *create_inventory() {
    inventory *inv = (inventory *)malloc(sizeof(inventory));
    inv->head = NULL;
    inv->tail = NULL;
    inv->size = 0;
    return inv;
}

void add_item(inventory *inv, item *item) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = *item;
    new_node->next = NULL;
    if (inv->head == NULL) {
        inv->head = new_node;
        inv->tail = new_node;
    } else {
        inv->tail->next = new_node;
        inv->tail = new_node;
    }
    inv->size++;
}

item *find_item(inventory *inv, int id) {
    node *current = inv->head;
    while (current != NULL) {
        if (current->data.id == id) {
            return &current->data;
        }
        current = current->next;
    }
    return NULL;
}

void remove_item(inventory *inv, int id) {
    node *current = inv->head;
    node *previous = NULL;
    while (current != NULL) {
        if (current->data.id == id) {
            if (previous == NULL) {
                inv->head = current->next;
            } else {
                previous->next = current->next;
            }
            if (current == inv->tail) {
                inv->tail = previous;
            }
            free(current);
            inv->size--;
            return;
        }
        previous = current;
        current = current->next;
    }
}

void print_inventory(inventory *inv) {
    node *current = inv->head;
    while (current != NULL) {
        printf("ID: %d, Name: %s, Quantity: %d, Price: %f\n", current->data.id, current->data.name, current->data.quantity, current->data.price);
        current = current->next;
    }
}

int main() {
    inventory *inv = create_inventory();
    item item1 = {1, "Apple", 10, 1.0};
    item item2 = {2, "Banana", 5, 1.5};
    item item3 = {3, "Orange", 3, 2.0};
    add_item(inv, &item1);
    add_item(inv, &item2);
    add_item(inv, &item3);
    print_inventory(inv);
    item *found_item = find_item(inv, 2);
    if (found_item != NULL) {
        printf("Found item: %d, %s, %d, %f\n", found_item->id, found_item->name, found_item->quantity, found_item->price);
    }
    remove_item(inv, 2);
    print_inventory(inv);
    return 0;
}