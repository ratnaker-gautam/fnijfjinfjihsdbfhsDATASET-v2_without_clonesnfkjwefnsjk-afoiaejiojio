//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_ITEMS 100
#define MAX_ORDER_SIZE 10

typedef struct {
    char name[50];
    float price;
} item;

typedef struct {
    int size;
    item order[MAX_ORDER_SIZE];
} order;

void init_items() {
    item items[MAX_ITEMS];
    int i;

    strcpy(items[0].name, "Coffee");
    items[0].price = 2.50;

    strcpy(items[1].name, "Tea");
    items[1].price = 1.50;

    strcpy(items[2].name, "Cake");
    items[2].price = 3.50;

    for (i = 0; i < MAX_ITEMS; i++) {
        printf("%s - $%.2f\n", items[i].name, items[i].price);
    }
}

void add_to_order(order* o) {
    int i;

    printf("Enter the size of your order: ");
    scanf("%d", &o->size);

    for (i = 0; i < o->size; i++) {
        printf("Enter the name of item %d: ", i+1);
        scanf("%s", o->order[i].name);

        while (true) {
            printf("Enter the price of %s: ", o->order[i].name);
            if (scanf("%f", &o->order[i].price) == 1) {
                break;
            } else {
                printf("Invalid input. Please enter a number.\n");
                fflush(stdin);
            }
        }
    }
}

void print_order(order o) {
    int i;

    printf("Order:\n");
    for (i = 0; i < o.size; i++) {
        printf("%s - $%.2f\n", o.order[i].name, o.order[i].price);
    }

    printf("Total: $%.2f\n", o.order[0].price * o.size);
}

int main() {
    init_items();

    order o;
    add_to_order(&o);

    print_order(o);

    return 0;
}