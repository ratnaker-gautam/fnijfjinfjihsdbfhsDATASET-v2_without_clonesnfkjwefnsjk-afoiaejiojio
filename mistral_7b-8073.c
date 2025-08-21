//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    int stock;
    float price;
} Item;

typedef struct {
    int id;
    char name[50];
    Item items[10];
    int count;
} Order;

void addItem(Item *item, char *name, int stock, float price) {
    strcpy(item->name, name);
    item->stock = stock;
    item->price = price;
}

void printItem(Item item) {
    printf("| %-20s | %4d | %.2f |\n", item.name, item.stock, item.price);
}

void printOrder(Order order) {
    printf("|------|-------|-------|\n");
    printf("| Order | Item  | Quantity | Total |\n");
    printf("|------|-------|---------|-------|\n");

    for (int i = 0; i < order.count; ++i) {
        printItem(order.items[i]);
        float total = order.items[i].stock * order.items[i].price;
        printf("| %-5d | %-20s | %8d | %.2f |\n", order.id, order.items[i].name, order.items[i].stock, total);
    }

    printf("|------|-------|---------|-------|\n");
    printf("| Total |       |         | %.2f |\n", calculateTotal(&order));
}

int calculateTotal(Order *order) {
    int total = 0;

    for (int i = 0; i < order->count; ++i) {
        total += order->items[i].stock * order->items[i].price;
    }

    return total;
}

void addItemToOrder(Order *order, Item item, int quantity) {
    if (item.stock >= quantity) {
        order->items[order->count++] = item;
        item.stock -= quantity;
    } else {
        printf("Error: Not enough stock for item %s.\n", item.name);
    }
}

int main() {
    Item medicines[10] = {0};

    addItem(&medicines[0], "Aspirin", 100, 5.00);
    addItem(&medicines[1], "Paracetamol", 50, 3.50);
    addItem(&medicines[2], "Ibuprofen", 20, 7.50);
    addItem(&medicines[3], "Acetaminophen", 30, 4.50);

    Order myOrder = {1, "John Doe", {0}, 0};

    addItemToOrder(&myOrder, medicines[0], 20);
    addItemToOrder(&myOrder, medicines[1], 15);
    addItemToOrder(&myOrder, medicines[2], 10);

    printOrder(myOrder);

    return 0;
}