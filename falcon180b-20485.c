//Falcon-180B DATASET v1.0 Category: Data mining ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_TRANSACTIONS 1000
#define MAX_CATEGORIES 10

typedef struct {
    int itemId;
    char itemName[20];
    int price;
    int quantity;
} Item;

typedef struct {
    int transactionId;
    int numItems;
    int items[MAX_ITEMS];
} Transaction;

typedef struct {
    int categoryId;
    char categoryName[20];
} Category;

Item items[MAX_ITEMS];
Transaction transactions[MAX_TRANSACTIONS];
Category categories[MAX_CATEGORIES];

void generateRandomItems() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].itemId = i+1;
        sprintf(items[i].itemName, "Item %d", i+1);
        items[i].price = rand() % 100 + 1;
        items[i].quantity = rand() % 50 + 1;
    }
}

void generateRandomTransactions() {
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        transactions[i].transactionId = i+1;
        transactions[i].numItems = rand() % 10 + 1;
        for (int j = 0; j < transactions[i].numItems; j++) {
            transactions[i].items[j] = rand() % MAX_ITEMS + 1;
        }
    }
}

void generateRandomCategories() {
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        categories[i].categoryId = i+1;
        sprintf(categories[i].categoryName, "Category %d", i+1);
    }
}

void printItems() {
    printf("ITEMS:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%d. %s - $%d (%d available)\n", items[i].itemId, items[i].itemName, items[i].price, items[i].quantity);
    }
}

void printTransactions() {
    printf("\nTRANSACTIONS:\n");
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        printf("Transaction %d:\n", transactions[i].transactionId);
        for (int j = 0; j < transactions[i].numItems; j++) {
            printf("\t%d. %s - $%d (%d available)\n", transactions[i].items[j], items[transactions[i].items[j]-1].itemName, items[transactions[i].items[j]-1].price, items[transactions[i].items[j]-1].quantity);
        }
    }
}

void printCategories() {
    printf("\nCATEGORIES:\n");
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        printf("%d. %s\n", categories[i].categoryId, categories[i].categoryName);
    }
}

int main() {
    generateRandomItems();
    generateRandomTransactions();
    generateRandomCategories();

    printItems();
    printTransactions();
    printCategories();

    return 0;
}