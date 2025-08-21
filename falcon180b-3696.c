//Falcon-180B DATASET v1.0 Category: Data mining ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_TRANSACTIONS 10000

typedef struct {
    int itemID;
    int frequency;
} itemFrequency;

typedef struct {
    int transactionID;
    int numItems;
    int* items;
} transaction;

void readTransactions(transaction transactions[], int numTransactions) {
    for (int i = 0; i < numTransactions; i++) {
        printf("Enter the number of items in transaction %d: ", i + 1);
        scanf("%d", &transactions[i].numItems);
        transactions[i].items = (int*) malloc(transactions[i].numItems * sizeof(int));
        printf("Enter the items in transaction %d: ", i + 1);
        for (int j = 0; j < transactions[i].numItems; j++) {
            scanf("%d", &transactions[i].items[j]);
        }
    }
}

void countItemFrequencies(transaction transactions[], int numTransactions, itemFrequency* itemFrequencies) {
    for (int i = 0; i < numTransactions; i++) {
        for (int j = 0; j < transactions[i].numItems; j++) {
            int itemID = transactions[i].items[j];
            int frequency = 1;
            for (int k = 0; k < i; k++) {
                int found = 0;
                for (int l = 0; l < transactions[k].numItems; l++) {
                    if (transactions[k].items[l] == itemID) {
                        frequency++;
                        found = 1;
                        break;
                    }
                }
                if (found) break;
            }
            itemFrequencies[itemID].frequency += frequency;
        }
    }
}

void printItemFrequencies(itemFrequency* itemFrequencies, int numItems) {
    for (int i = 0; i < numItems; i++) {
        printf("%d: %d\n", i, itemFrequencies[i].frequency);
    }
}

int main() {
    int numTransactions;
    printf("Enter the number of transactions: ");
    scanf("%d", &numTransactions);

    transaction transactions[MAX_TRANSACTIONS];
    readTransactions(transactions, numTransactions);

    itemFrequency itemFrequencies[MAX_ITEMS];
    countItemFrequencies(transactions, numTransactions, itemFrequencies);

    printItemFrequencies(itemFrequencies, MAX_ITEMS);

    return 0;
}