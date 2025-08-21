//Falcon-180B DATASET v1.0 Category: Data mining ; Style: authentic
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
} Item;

typedef struct {
    int num_items;
    Item items[MAX_ITEMS];
} Transaction;

void generateRandomItem(Item* item) {
    sprintf(item->name, "Item %d", rand() % MAX_ITEMS);
    item->price = rand() % 100;
    item->category = rand() % MAX_CATEGORIES;
}

void generateRandomTransaction(Transaction* transaction) {
    int num_items = rand() % MAX_ITEMS + 1;
    transaction->num_items = num_items;

    for (int i = 0; i < num_items; i++) {
        Item item;
        generateRandomItem(&item);
        transaction->items[i] = item;
    }
}

void printTransaction(Transaction* transaction) {
    printf("Transaction:\n");
    for (int i = 0; i < transaction->num_items; i++) {
        printf("- %s ($%d) [Category %d]\n", transaction->items[i].name, transaction->items[i].price, transaction->items[i].category);
    }
}

int main() {
    srand(time(NULL));

    Item items[MAX_ITEMS];
    for (int i = 0; i < MAX_ITEMS; i++) {
        Item item;
        generateRandomItem(&item);
        items[i] = item;
    }

    Transaction transactions[MAX_TRANSACTIONS];
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        Transaction transaction;
        generateRandomTransaction(&transaction);
        transactions[i] = transaction;
    }

    // Example usage of the generated data
    printf("Randomly generated items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("- %s ($%d) [Category %d]\n", items[i].name, items[i].price, items[i].category);
    }

    printf("\nRandomly generated transactions:\n");
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        printTransaction(&transactions[i]);
    }

    return 0;
}