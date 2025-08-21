//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

struct warehouse {
    int capacity;
    int inventory[100];
    int front;
    int rear;
};

struct warehouse create_warehouse(int capacity) {
    struct warehouse warehouse;
    warehouse.capacity = capacity;
    warehouse.front = 0;
    warehouse.rear = -1;
    return warehouse;
}

int is_empty(struct warehouse w) {
    return w.front == -1;
}

int is_full(struct warehouse w) {
    return w.rear >= w.capacity;
}

void insert_inventory(struct warehouse *w, int inventory) {
    if (is_full(*w)) {
        printf("Warehouse is full. Cannot add more inventory.\n");
        return;
    }
    if (is_empty(*w)) {
        w->rear = w->front = 0;
    }
    w->inventory[++w->rear] = inventory;
}

int remove_inventory(struct warehouse *w) {
    if (is_empty(*w)) {
        printf("Warehouse is empty. Cannot remove inventory.\n");
        return -1;
    }
    int inventory = w->inventory[w->front];
    w->front = (w->front + 1) % w->capacity;
    return inventory;
}

int main() {
    struct warehouse w = create_warehouse(100);
    insert_inventory(&w, 10);
    insert_inventory(&w, 20);
    insert_inventory(&w, 30);
    printf("Inventory: ");
    for (int i = w.front; i <= w.rear; i++) {
        printf("%d ", w.inventory[i]);
    }
    printf("\n");
    printf("Removing inventory: ");
    int removed_inventory = remove_inventory(&w);
    printf("%d\n", removed_inventory);
    return 0;
}