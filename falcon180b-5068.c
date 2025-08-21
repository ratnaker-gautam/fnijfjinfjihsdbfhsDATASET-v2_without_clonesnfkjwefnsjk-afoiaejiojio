//Falcon-180B DATASET v1.0 Category: Data mining ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define NUM_ITEMS 10
#define NUM_TRANSACTIONS 100
#define NUM_CATEGORIES 3

typedef struct {
    int id;
    char name[20];
    float price;
    int category;
} item;

typedef struct {
    int transaction_id;
    int num_items;
    item items[NUM_ITEMS];
} transaction;

void generate_data(item* items, int num_items) {
    for(int i = 0; i < num_items; i++) {
        items[i].id = i + 1;
        sprintf(items[i].name, "Item %d", i + 1);
        items[i].price = (float)i / 10.0;
        items[i].category = rand() % NUM_CATEGORIES;
    }
}

void generate_transactions(transaction* transactions, int num_transactions) {
    for(int i = 0; i < num_transactions; i++) {
        transactions[i].transaction_id = i + 1;
        transactions[i].num_items = rand() % 5 + 1;
        for(int j = 0; j < transactions[i].num_items; j++) {
            transactions[i].items[j].id = rand() % NUM_ITEMS + 1;
            transactions[i].items[j].category = rand() % NUM_CATEGORIES;
        }
    }
}

void print_item(item* item) {
    printf("ID: %d\n", item->id);
    printf("Name: %s\n", item->name);
    printf("Price: $%.2f\n", item->price);
    printf("Category: %d\n", item->category);
    printf("\n");
}

void print_transaction(transaction* transaction) {
    printf("Transaction ID: %d\n", transaction->transaction_id);
    printf("Number of items: %d\n", transaction->num_items);
    for(int i = 0; i < transaction->num_items; i++) {
        print_item(&transaction->items[i]);
    }
    printf("\n");
}

void sort_transactions(transaction* transactions, int num_transactions, int (*compare)(const void*, const void*)) {
    qsort(transactions, num_transactions, sizeof(transaction), compare);
}

int compare_price(const void* a, const void* b) {
    transaction* ta = (transaction*)a;
    transaction* tb = (transaction*)b;
    return ta->items[0].price - tb->items[0].price;
}

int compare_category(const void* a, const void* b) {
    transaction* ta = (transaction*)a;
    transaction* tb = (transaction*)b;
    return ta->items[0].category - tb->items[0].category;
}

int main() {
    srand(time(NULL));

    item items[NUM_ITEMS];
    generate_data(items, NUM_ITEMS);

    transaction transactions[NUM_TRANSACTIONS];
    generate_transactions(transactions, NUM_TRANSACTIONS);

    printf("Unsorted transactions:\n");
    for(int i = 0; i < NUM_TRANSACTIONS; i++) {
        print_transaction(&transactions[i]);
    }

    sort_transactions(transactions, NUM_TRANSACTIONS, compare_price);
    printf("\nSorted by price:\n");
    for(int i = 0; i < NUM_TRANSACTIONS; i++) {
        print_transaction(&transactions[i]);
    }

    sort_transactions(transactions, NUM_TRANSACTIONS, compare_category);
    printf("\nSorted by category:\n");
    for(int i = 0; i < NUM_TRANSACTIONS; i++) {
        print_transaction(&transactions[i]);
    }

    return 0;
}