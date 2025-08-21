//Falcon-180B DATASET v1.0 Category: Data mining ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_TRANSACTIONS 1000
#define MAX_ITEMS_PER_TRANSACTION 10

typedef struct {
    char name[50];
    int price;
} Item;

typedef struct {
    int num_items;
    Item items[MAX_ITEMS_PER_TRANSACTION];
} Transaction;

int compare_items(const void *a, const void *b) {
    Item *item1 = (Item *)a;
    Item *item2 = (Item *)b;
    if (item1->price > item2->price) {
        return 1;
    } else if (item1->price < item2->price) {
        return -1;
    } else {
        return 0;
    }
}

void generate_random_data(Transaction *transactions, int num_transactions) {
    int i, j;
    for (i = 0; i < num_transactions; i++) {
        transactions[i].num_items = rand() % MAX_ITEMS_PER_TRANSACTION + 1;
        for (j = 0; j < transactions[i].num_items; j++) {
            sprintf(transactions[i].items[j].name, "Item %d", rand() % MAX_ITEMS);
            transactions[i].items[j].price = rand() % 100;
        }
    }
}

void display_items(Item *items, int num_items) {
    int i;
    for (i = 0; i < num_items; i++) {
        printf("%s - $%d\n", items[i].name, items[i].price);
    }
}

void display_transactions(Transaction *transactions, int num_transactions) {
    int i, j;
    for (i = 0; i < num_transactions; i++) {
        printf("Transaction %d:\n", i + 1);
        qsort(transactions[i].items, transactions[i].num_items, sizeof(Item), compare_items);
        for (j = 0; j < transactions[i].num_items; j++) {
            printf("%s - $%d\n", transactions[i].items[j].name, transactions[i].items[j].price);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Transaction transactions[MAX_TRANSACTIONS];
    int num_transactions = rand() % MAX_TRANSACTIONS + 1;
    generate_random_data(transactions, num_transactions);
    display_transactions(transactions, num_transactions);
    return 0;
}