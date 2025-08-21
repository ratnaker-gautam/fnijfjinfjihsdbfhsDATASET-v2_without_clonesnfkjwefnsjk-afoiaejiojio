//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

typedef struct item {
    char name[50];
    int quantity;
    int cost;
} item;

typedef struct warehouse {
    char name[50];
    int capacity;
    int current_items[100];
    int current_value;
} warehouse;

void init_warehouse(warehouse *w) {
    w->capacity = 100;
    for (int i = 0; i < w->capacity; i++) {
        w->current_items[i] = 0;
        w->current_value = 0;
    }
}

void add_item(warehouse *w, item *i) {
    if (w->current_items[i->quantity] > 0) {
        w->current_items[i->quantity]--;
        w->current_value += i->cost;
    } else {
        printf("Sorry, no more %s in the warehouse.\n", i->name);
    }
}

void remove_item(warehouse *w, int quantity) {
    if (w->current_items[quantity] > 0) {
        w->current_items[quantity]--;
        w->current_value -= w->current_items[quantity] * w->current_items[quantity];
    } else {
        printf("Sorry, no more %d of %s in the warehouse.\n", quantity, w->name);
    }
}

int main() {
    srand(time(NULL));
    warehouse w1;
    warehouse w2;
    init_warehouse(&w1);
    init_warehouse(&w2);
    item i1;
    item i2;
    i1.name[0] = 'a';
    i1.name[1] = 'r';
    i1.name[2] ='m';
    i1.name[3] = 'o';
    i1.name[4] = '\0';
    i1.quantity = 10;
    i1.cost = 5;
    i2.name[0] = 'b';
    i2.name[1] = 'l';
    i2.name[2] = 'a';
    i2.name[3] = 'c';
    i2.name[4] = '\0';
    i2.quantity = 20;
    i2.cost = 10;
    add_item(&w1, &i1);
    add_item(&w2, &i2);
    remove_item(&w1, 10);
    remove_item(&w2, 5);
    printf("Warehouse 1: %s (%d items, $%d)\n", w1.name, w1.current_items[0], w1.current_value);
    printf("Warehouse 2: %s (%d items, $%d)\n", w2.name, w2.current_items[0], w2.current_value);
    return 0;
}