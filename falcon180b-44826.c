//Falcon-180B DATASET v1.0 Category: Data mining ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ITEMS_PER_TRANSACTION 10
#define NUM_TRANSACTIONS 1000

typedef struct {
    char name[50];
    int quantity;
    double price;
} Item;

typedef struct {
    int num_items;
    Item items[MAX_ITEMS];
} Transaction;

void generate_random_data(Transaction transactions[NUM_TRANSACTIONS]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_TRANSACTIONS; i++) {
        transactions[i].num_items = rand() % MAX_ITEMS_PER_TRANSACTION + 1;

        for (int j = 0; j < transactions[i].num_items; j++) {
            strcpy(transactions[i].items[j].name, "Item ");
            transactions[i].items[j].name[strlen(transactions[i].items[j].name) - 1] = 'A' + i;

            transactions[i].items[j].quantity = rand() % 100 + 1;
            transactions[i].items[j].price = rand() % 1000 / 100.0;
        }
    }
}

void print_item(Item item) {
    printf("%s (%d units) - $%.2f\n", item.name, item.quantity, item.price);
}

void print_transaction(Transaction transaction) {
    printf("Transaction %d:\n", transaction.num_items);

    for (int i = 0; i < transaction.num_items; i++) {
        print_item(transaction.items[i]);
    }
}

int main() {
    Transaction transactions[NUM_TRANSACTIONS];

    generate_random_data(transactions);

    for (int i = 0; i < NUM_TRANSACTIONS; i++) {
        print_transaction(transactions[i]);
    }

    return 0;
}