//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100

struct Category {
    char name[20];
    int count;
};

struct Item {
    char name[100];
    float price;
    char category[20];
};

void addCategory(struct Category* categories, int numCategories, char* name) {
    int i;
    for (i = 0; i < numCategories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            categories[i].count++;
            return;
        }
    }
    strcpy(categories[numCategories].name, name);
    categories[numCategories].count = 1;
    numCategories++;
}

void addItem(struct Item* items, int numItems, char* name, char* category, float price) {
    strcpy(items[numItems].name, name);
    strcpy(items[numItems].category, category);
    items[numItems].price = price;
    numItems++;
}

void printCategories(struct Category* categories, int numCategories) {
    printf("Categories:\n");
    for (int i = 0; i < numCategories; i++) {
        printf("%s: %d\n", categories[i].name, categories[i].count);
    }
}

void printItems(struct Item* items, int numItems) {
    printf("\nItems:\n");
    for (int i = 0; i < numItems; i++) {
        printf("Name: %s\nCategory: %s\nPrice: $%.2f\n", items[i].name, items[i].category, items[i].price);
    }
}

int main() {
    struct Category categories[MAX_CATEGORIES];
    int numCategories = 0;
    struct Item items[MAX_ITEMS];
    int numItems = 0;

    addCategory(categories, numCategories, "Food");
    addCategory(categories, numCategories, "Transportation");
    addCategory(categories, numCategories, "Entertainment");

    addItem(items, numItems, "Groceries", "Food", 50.00);
    addItem(items, numItems, "Gas", "Transportation", 30.00);
    addItem(items, numItems, "Movie Ticket", "Entertainment", 10.00);

    printCategories(categories, numCategories);
    printItems(items, numItems);

    return 0;
}