//Falcon-180B DATASET v1.0 Category: Data mining ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_TRANSACTIONS 10000
#define MAX_ITEMS_PER_TRANSACTION 50

typedef struct {
    char name[50];
    int id;
} item;

typedef struct {
    int num_items;
    item items[MAX_ITEMS_PER_TRANSACTION];
} transaction;

void generate_random_data(transaction *transactions, int num_transactions) {
    for (int i = 0; i < num_transactions; i++) {
        transactions[i].num_items = rand() % MAX_ITEMS_PER_TRANSACTION + 1;
        for (int j = 0; j < transactions[i].num_items; j++) {
            strcpy(transactions[i].items[j].name, "item_");
            transactions[i].items[j].id = rand() % MAX_ITEMS;
        }
    }
}

int main() {
    transaction transactions[MAX_TRANSACTIONS];
    generate_random_data(transactions, MAX_TRANSACTIONS);

    item items[MAX_ITEMS];
    int num_items = 0;

    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        for (int j = 0; j < transactions[i].num_items; j++) {
            if (num_items >= MAX_ITEMS) {
                printf("Error: Maximum number of items exceeded.\n");
                exit(1);
            }
            strcpy(items[num_items].name, transactions[i].items[j].name);
            items[num_items].id = transactions[i].items[j].id;
            num_items++;
        }
    }

    printf("Number of items: %d\n", num_items);

    return 0;
}