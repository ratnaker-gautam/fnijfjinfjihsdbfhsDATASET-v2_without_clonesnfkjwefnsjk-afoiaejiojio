//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <pthread.h>

#define MAX_ITEM_NUM 100
#define MAX_CUSTOMER_NUM 10

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct Customer {
    char name[50];
    int customer_id;
    int order_num;
    Item items[MAX_ITEM_NUM];
} Customer;

Customer customers[MAX_CUSTOMER_NUM] = {
    {"John Doe", 1, 1, {"Item 1", 10, 10.0, "Item 2", 5, 20.0}},
    {"Jane Doe", 2, 2, {"Item 1", 20, 10.0, "Item 2", 10, 20.0}}
};

Item items[MAX_ITEM_NUM] = {
    {"Item 1", 100, 10.0},
    {"Item 2", 50, 20.0},
    {"Item 3", 20, 30.0}
};

void add_item(Item item) {
    int i = 0;
    for (i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] == '\0') {
            items[i] = item;
            return;
        }
    }

    printf("Error: Item limit reached.\n");
}

void remove_item(char *name) {
    int i = 0;
    for (i = 0; i < MAX_ITEM_NUM; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void update_item(char *name, Item item) {
    int i = 0;
    for (i = 0; i < MAX_ITEM_NUM; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i] = item;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void add_customer(Customer customer) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMER_NUM; i++) {
        if (customers[i].name[0] == '\0') {
            customers[i] = customer;
            return;
        }
    }

    printf("Error: Customer limit reached.\n");
}

void remove_customer(char *name) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMER_NUM; i++) {
        if (strcmp(customers[i].name, name) == 0) {
            customers[i].name[0] = '\0';
            return;
        }
    }

    printf("Error: Customer not found.\n");
}

void update_customer(char *name, Customer customer) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMER_NUM; i++) {
        if (strcmp(customers[i].name, name) == 0) {
            customers[i] = customer;
            return;
        }
    }

    printf("Error: Customer not found.\n");
}

int main() {
    int i = 0;
    for (i = 0; i < MAX_ITEM_NUM; i++) {
        printf("%s, %d, %f\n", items[i].name, items[i].quantity, items[i].price);
    }

    printf("\n");

    for (i = 0; i < MAX_CUSTOMER_NUM; i++) {
        printf("%s, %d, %d\n", customers[i].name, customers[i].customer_id, customers[i].order_num);
    }

    return 0;
}