//Falcon-180B DATASET v1.0 Category: Data mining ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 1000
#define MAX_TRANSACTIONS 10000
#define MAX_ITEMS_PER_TRANSACTION 10

typedef struct {
    int id;
    char name[50];
    float price;
} item_t;

typedef struct {
    int num_items;
    item_t items[MAX_ITEMS];
} transaction_t;

int main() {
    srand(time(NULL));

    // generate random items
    item_t items[MAX_ITEMS];
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].id = i;
        sprintf(items[i].name, "Item %d", i);
        items[i].price = rand() % 100;
    }

    // generate random transactions
    transaction_t transactions[MAX_TRANSACTIONS];
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        transactions[i].num_items = rand() % MAX_ITEMS_PER_TRANSACTION + 1;
        for (int j = 0; j < transactions[i].num_items; j++) {
            transactions[i].items[j].id = rand() % MAX_ITEMS;
            transactions[i].items[j].price = items[transactions[i].items[j].id].price;
        }
    }

    // print transactions
    printf("Transactions:\n");
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        printf("Transaction %d:\n", i);
        for (int j = 0; j < transactions[i].num_items; j++) {
            printf("Item %d: $%.2f\n", transactions[i].items[j].id, transactions[i].items[j].price);
        }
    }

    return 0;
}