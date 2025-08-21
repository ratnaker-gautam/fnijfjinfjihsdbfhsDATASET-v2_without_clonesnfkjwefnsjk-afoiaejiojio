//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: optimized
#include<stdio.h>
#include<stdlib.h>

struct warehouse {
    int id;
    char name[100];
    int capacity;
    int available_space;
    int occupied_space;
};

void create_warehouse(struct warehouse *w) {
    w->id = 0;
    w->name[0] = '\0';
    w->capacity = 0;
    w->available_space = 0;
    w->occupied_space = 0;
}

void destroy_warehouse(struct warehouse *w) {
    w->id = 0;
    w->name[0] = '\0';
    w->capacity = 0;
    w->available_space = 0;
    w->occupied_space = 0;
}

void add_items_to_warehouse(struct warehouse *w, int items) {
    w->available_space -= items;
    w->occupied_space += items;
}

void remove_items_from_warehouse(struct warehouse *w, int items) {
    w->available_space += items;
    w->occupied_space -= items;
}

void display_warehouse_info(struct warehouse *w) {
    printf("Warehouse %d : %s\n", w->id, w->name);
    printf("Capacity : %d\n", w->capacity);
    printf("Available space : %d\n", w->available_space);
    printf("Occupied space : %d\n", w->occupied_space);
}

int main() {
    struct warehouse w1, w2, w3;
    create_warehouse(&w1);
    create_warehouse(&w2);
    create_warehouse(&w3);
    add_items_to_warehouse(&w1, 50);
    add_items_to_warehouse(&w2, 100);
    add_items_to_warehouse(&w3, 150);
    display_warehouse_info(&w1);
    display_warehouse_info(&w2);
    display_warehouse_info(&w3);
    remove_items_from_warehouse(&w1, 50);
    remove_items_from_warehouse(&w2, 50);
    remove_items_from_warehouse(&w3, 50);
    display_warehouse_info(&w1);
    display_warehouse_info(&w2);
    display_warehouse_info(&w3);
    destroy_warehouse(&w1);
    destroy_warehouse(&w2);
    destroy_warehouse(&w3);
    return 0;
}