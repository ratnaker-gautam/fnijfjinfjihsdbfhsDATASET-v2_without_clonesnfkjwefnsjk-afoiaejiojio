//Falcon-180B DATASET v1.0 Category: Data mining ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_TRANSACTIONS 1000
#define MAX_CATEGORIES 10
#define MAX_CATEGORY_NAME 20

typedef struct {
    char name[MAX_CATEGORY_NAME];
    int count;
} Category;

typedef struct {
    int item1;
    int item2;
} Transaction;

Transaction transactions[MAX_TRANSACTIONS];
Category categories[MAX_CATEGORIES];
int numTransactions;
int numCategories;

void initialize() {
    numTransactions = 0;
    numCategories = 0;
}

void addTransaction(int item1, int item2) {
    if (numTransactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions exceeded.\n");
        return;
    }
    transactions[numTransactions].item1 = item1;
    transactions[numTransactions].item2 = item2;
    numTransactions++;
}

void addCategory(char* name) {
    if (numCategories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories exceeded.\n");
        return;
    }
    strncpy(categories[numCategories].name, name, MAX_CATEGORY_NAME);
    categories[numCategories].count = 0;
    numCategories++;
}

void countCategoryOccurrences() {
    for (int i = 0; i < numTransactions; i++) {
        for (int j = 0; j < numCategories; j++) {
            if (transactions[i].item1 == categories[j].count || transactions[i].item2 == categories[j].count) {
                categories[j].count++;
            }
        }
    }
}

void printCategoryOccurrences() {
    for (int i = 0; i < numCategories; i++) {
        printf("%s: %d\n", categories[i].name, categories[i].count);
    }
}

int main() {
    initialize();
    addCategory("Electronics");
    addCategory("Clothing");
    addCategory("Books");
    addTransaction(1, 2);
    addTransaction(2, 3);
    addTransaction(3, 1);
    addTransaction(4, 5);
    addTransaction(5, 6);
    countCategoryOccurrences();
    printCategoryOccurrences();
    return 0;
}