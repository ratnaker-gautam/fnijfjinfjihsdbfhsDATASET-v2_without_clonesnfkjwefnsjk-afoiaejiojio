//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS_PER_CATEGORY 20
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} expenseItem;

typedef struct {
    char name[MAX_NAME_LENGTH];
    expenseItem items[MAX_ITEMS_PER_CATEGORY];
    int numItems;
} expenseCategory;

expenseCategory categories[MAX_CATEGORIES];
int numCategories;

void addCategory(char* name) {
    numCategories++;
    strcpy(categories[numCategories - 1].name, name);
    categories[numCategories - 1].numItems = 0;
}

void addItem(int categoryIndex, char* name, float amount) {
    if (categories[categoryIndex].numItems >= MAX_ITEMS_PER_CATEGORY) {
        printf("Category %s is full.\n", categories[categoryIndex].name);
        return;
    }
    strcpy(categories[categoryIndex].items[categories[categoryIndex].numItems].name, name);
    categories[categoryIndex].items[categories[categoryIndex].numItems].amount = amount;
    categories[categoryIndex].numItems++;
}

void printCategory(int categoryIndex) {
    printf("Category: %s\n", categories[categoryIndex].name);
    for (int i = 0; i < categories[categoryIndex].numItems; i++) {
        printf("Item %d: %s - $%.2f\n", i + 1, categories[categoryIndex].items[i].name, categories[categoryIndex].items[i].amount);
    }
    printf("\n");
}

void printSummary() {
    printf("Expense Summary:\n");
    for (int i = 0; i < numCategories; i++) {
        float total = 0.0;
        for (int j = 0; j < categories[i].numItems; j++) {
            total += categories[i].items[j].amount;
        }
        printf("Category %s: $%.2f\n", categories[i].name, total);
    }
}

int main() {
    addCategory("Food");
    addCategory("Clothing");
    addCategory("Entertainment");

    addItem(0, "Groceries", 100.00);
    addItem(0, "Dining Out", 50.00);
    addItem(1, "Shoes", 75.00);
    addItem(1, "Shirt", 30.00);
    addItem(2, "Movie Ticket", 10.00);

    printCategory(0);
    printCategory(1);
    printCategory(2);

    printSummary();

    return 0;
}