//Falcon-180B DATASET v1.0 Category: Data mining ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 1000
#define MAX_TRANSACTIONS 10000
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    int price;
    int category;
} Item;

typedef struct {
    int item1;
    int item2;
    int item3;
} Transaction;

Item items[MAX_ITEMS];
Transaction transactions[MAX_TRANSACTIONS];

void generateRandomItems() {
    srand(time(NULL));

    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, "Item ");
        items[i].name[7] = '0' + i;
        items[i].price = rand() % 1000;
        items[i].category = rand() % MAX_CATEGORIES;
    }
}

void generateRandomTransactions() {
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        transactions[i].item1 = rand() % MAX_ITEMS;
        transactions[i].item2 = rand() % MAX_ITEMS;
        transactions[i].item3 = rand() % MAX_ITEMS;
    }
}

void printItem(Item item) {
    printf("%s - $%d - Category %d\n", item.name, item.price, item.category);
}

void printTransaction(Transaction transaction) {
    printf("Transaction %d: ", transaction.item1);
    printItem(items[transaction.item1]);
    printf(" + ");
    printItem(items[transaction.item2]);
    printf(" + ");
    printItem(items[transaction.item3]);
    printf(" = $%d\n", items[transaction.item1].price + items[transaction.item2].price + items[transaction.item3].price);
}

int main() {
    generateRandomItems();
    generateRandomTransactions();

    int choice;

    while (1) {
        printf("\n1. Print random transaction\n2. Print all transactions\n3. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int index = rand() % MAX_TRANSACTIONS;
            printTransaction(transactions[index]);
        } else if (choice == 2) {
            for (int i = 0; i < MAX_TRANSACTIONS; i++) {
                printTransaction(transactions[i]);
            }
        } else if (choice == 3) {
            break;
        }
    }

    return 0;
}