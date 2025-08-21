//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 255

typedef struct {
    char name[MAX_NAME_LEN];
    int stock;
} Item;

Item items[MAX_ITEMS];
int num_items = 0;

void add_item(const char *name, int quantity) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strcpy(items[num_items].name, name);
    items[num_items].stock = quantity;
    num_items++;
}

void remove_item(const char *name) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            memmove(&items[i], &items[i + 1], (num_items - i - 1) * sizeof(Item));
            num_items--;
            break;
        }
    }
}

void display_items() {
    int i;
    for (i = 0; i < num_items; i++) {
        printf("%s: %d\n", items[i].name, items[i].stock);
    }
}

int main(void) {
    add_item("Aspirin", 50);
    add_item("Paracetamol", 30);
    add_item("Ibuprofen", 25);

    display_items();

    remove_item("Paracetamol");

    display_items();

    return 0;
}