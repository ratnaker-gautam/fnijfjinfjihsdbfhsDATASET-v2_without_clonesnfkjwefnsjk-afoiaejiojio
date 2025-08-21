//Falcon-180B DATASET v1.0 Category: Data mining ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_TRANSACTIONS 1000
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    int price;
    int category;
} item;

typedef struct {
    int num_items;
    item items[MAX_ITEMS];
} transaction;

transaction transactions[MAX_TRANSACTIONS];
int num_transactions;

void generate_random_data() {
    srand(time(NULL));

    for (int i = 0; i < MAX_ITEMS; i++) {
        transactions[i].items[i].name[0] = '\0';
        transactions[i].items[i].price = rand() % 100;
        transactions[i].items[i].category = rand() % MAX_CATEGORIES;
    }

    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        transactions[i].num_items = rand() % 10 + 1;
        for (int j = 0; j < transactions[i].num_items; j++) {
            int item_index = rand() % MAX_ITEMS;
            strcpy(transactions[i].items[j].name, transactions[item_index].items[item_index].name);
            transactions[i].items[j].price = transactions[item_index].items[item_index].price;
            transactions[i].items[j].category = transactions[item_index].items[item_index].category;
        }
    }

    num_transactions = MAX_TRANSACTIONS;
}

void print_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        printf("Transaction %d:\n", i + 1);
        for (int j = 0; j < transactions[i].num_items; j++) {
            printf("Item: %s\n", transactions[i].items[j].name);
            printf("Price: $%d\n", transactions[i].items[j].price);
            printf("Category: %d\n", transactions[i].items[j].category);
            printf("\n");
        }
        printf("\n");
    }
}

int main() {
    generate_random_data();
    print_transactions();

    return 0;
}