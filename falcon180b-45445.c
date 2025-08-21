//Falcon-180B DATASET v1.0 Category: Data mining ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 1000
#define MAX_ITEMS_PER_TRANSACTION 10

struct item {
    char name[50];
    float price;
    int quantity;
};

void generate_random_data(struct item items[]) {
    srand(time(NULL));

    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].price = rand() % 1000;
        items[i].quantity = rand() % 100;
    }
}

void print_item(struct item item) {
    printf("Name: %s, Price: %f, Quantity: %d\n", item.name, item.price, item.quantity);
}

int main() {
    struct item items[MAX_ITEMS];

    generate_random_data(items);

    int num_transactions = rand() % 50 + 1;
    printf("Number of transactions: %d\n", num_transactions);

    for (int i = 0; i < num_transactions; i++) {
        int num_items_in_transaction = rand() % MAX_ITEMS_PER_TRANSACTION + 1;
        printf("Transaction %d contains %d items:\n", i+1, num_items_in_transaction);

        for (int j = 0; j < num_items_in_transaction; j++) {
            int index = rand() % MAX_ITEMS;
            printf("\tItem %d: ", j+1);
            print_item(items[index]);
        }
        printf("\n");
    }

    return 0;
}