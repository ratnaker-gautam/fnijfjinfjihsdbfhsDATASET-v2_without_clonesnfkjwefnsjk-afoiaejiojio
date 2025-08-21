//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000

typedef struct {
    char name[50];
    int count;
} Category;

typedef struct {
    char name[50];
    int category;
    float price;
} Item;

Category categories[MAX_CATEGORIES];
Item items[MAX_ITEMS];
int numCategories;
int numItems;

void addCategory(char* name) {
    categories[numCategories].name[0] = '\0';
    strcat(categories[numCategories].name, name);
    numCategories++;
}

int getCategoryIndex(char* name) {
    for (int i = 0; i < numCategories; i++) {
        if (!strcmp(categories[i].name, name)) {
            return i;
        }
    }
    addCategory(name);
    return numCategories - 1;
}

void addItem(char* name, int category, float price) {
    items[numItems].name[0] = '\0';
    strcat(items[numItems].name, name);
    items[numItems].category = category;
    items[numItems].price = price;
    numItems++;
}

void printItem(int index) {
    printf("Name: %s\n", items[index].name);
    printf("Category: %s\n", categories[items[index].category].name);
    printf("Price: $%.2f\n", items[index].price);
}

void printCategory(int index) {
    printf("Category: %s\n", categories[index].name);
    printf("Items:\n");
    for (int i = 0; i < numItems; i++) {
        if (items[i].category == index) {
            printItem(i);
        }
    }
}

void printAllItems() {
    printf("All Items:\n");
    for (int i = 0; i < numItems; i++) {
        printItem(i);
    }
}

int main() {
    addCategory("Food");
    addCategory("Clothing");
    addCategory("Entertainment");

    addItem("Milk", 0, 3.99);
    addItem("Bread", 0, 2.50);
    addItem("Shirt", 1, 19.99);
    addItem("Movie Ticket", 2, 12.00);

    printAllItems();

    printCategory(0);
    printCategory(1);
    printCategory(2);

    return 0;
}