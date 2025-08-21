//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_SIZE 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_SIZE];
    int quantity;
} Item;

Item warehouse[MAX_ITEMS];
int num_items = 0;

void add_item(char* name, int quantity) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Warehouse is full.\n");
        return;
    }
    strcpy(warehouse[num_items].name, name);
    warehouse[num_items].quantity = quantity;
    num_items++;
}

void remove_item(char* name) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            num_items--;
            break;
        }
    }
}

void display_items() {
    int i;
    printf("Warehouse contents:\n");
    for (i = 0; i < num_items; i++) {
        printf("%s - %d units\n", warehouse[i].name, warehouse[i].quantity);
    }
}

int main() {
    add_item("Apples", 100);
    add_item("Oranges", 50);
    display_items();
    remove_item("Apples");
    display_items();
    return 0;
}