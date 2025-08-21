//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 50
#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int count;
} Category;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int category;
    double price;
} Item;

Category categories[MAX_CATEGORIES];
Item items[MAX_ITEMS];
int numCategories, numItems;

void addCategory(char name[]) {
    for (int i = 0; i < numCategories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            printf("Category already exists.\n");
            return;
        }
    }
    strcpy(categories[numCategories].name, name);
    categories[numCategories].count = 0;
    numCategories++;
}

int getCategoryIndex(char name[]) {
    for (int i = 0; i < numCategories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void addItem(char name[], int categoryIndex, double price) {
    for (int i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Item already exists.\n");
            return;
        }
    }
    strcpy(items[numItems].name, name);
    items[numItems].category = categoryIndex;
    items[numItems].price = price;
    numItems++;
}

void printItemsByCategory(int categoryIndex) {
    printf("Items in category %s:\n", categories[categoryIndex].name);
    for (int i = 0; i < numItems; i++) {
        if (items[i].category == categoryIndex) {
            printf("%s - $%.2f\n", items[i].name, items[i].price);
        }
    }
}

void printTotalExpensesByCategory() {
    printf("Total expenses by category:\n");
    for (int i = 0; i < numCategories; i++) {
        double totalExpenses = 0.0;
        for (int j = 0; j < numItems; j++) {
            if (items[j].category == i) {
                totalExpenses += items[j].price;
            }
        }
        printf("%s - $%.2f\n", categories[i].name, totalExpenses);
    }
}

int main() {
    numCategories = 0;
    numItems = 0;
    addCategory("Groceries");
    addCategory("Entertainment");
    addItem("Milk", 0, 3.99);
    addItem("Bread", 0, 2.50);
    addItem("Movie Ticket", 1, 10.00);
    printItemsByCategory(0);
    printTotalExpensesByCategory();
    return 0;
}