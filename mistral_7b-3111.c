//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 20

typedef struct {
    char name[50];
    float amount;
} Category;

typedef struct {
    char description[50];
    float amount;
    Category *category;
} Item;

Category categories[MAX_CATEGORIES];
Item items[MAX_ITEMS];
int numCategories = 0, numItems = 0;

void addCategory(char *name) {
    if (numCategories < MAX_CATEGORIES) {
        strcpy(categories[numCategories].name, name);
        numCategories++;
    } else {
        printf("Maximum number of categories reached.\n");
    }
}

void addItem(char *description, float amount, char *categoryName) {
    if (numItems < MAX_ITEMS) {
        strcpy(items[numItems].description, description);
        items[numItems].amount = amount;
        for (int i = 0; i < numCategories; i++) {
            if (strcmp(categories[i].name, categoryName) == 0) {
                items[numItems].category = &categories[i];
                break;
            }
        }
        numItems++;
    } else {
        printf("Maximum number of items reached.\n");
    }
}

void displayReport() {
    float totalIncome = 0.0, totalExpenses = 0.0;
    for (int i = 0; i < numItems; i++) {
        if (items[i].category->amount > 0) {
            totalIncome += items[i].amount;
            printf("%s: %s - %s - %0.2f\n", items[i].category->name, items[i].description, (items[i].amount > 0) ? "Income" : "Expenses", abs(items[i].amount));
        }
        totalExpenses += (items[i].category->amount < 0) ? abs(items[i].amount) : 0;
    }
    printf("\nTotal Income: %0.2f\n", totalIncome);
    printf("Total Expenses: %0.2f\n", totalExpenses);
    printf("Net Worth: %0.2f\n", totalIncome - totalExpenses);
}

int main() {
    addCategory("Salary");
    addCategory("Rent");
    addCategory("Groceries");
    addCategory("Utilities");

    addItem("Monthly Salary", 3000.0, "Salary");
    addItem("Rent", -1000.0, "Rent");
    addItem("Groceries - Milk", 5.0, "Groceries");
    addItem("Groceries - Bread", 3.0, "Groceries");
    addItem("Utilities - Electricity", 50.0, "Utilities");
    addItem("Utilities - Gas", 30.0, "Utilities");

    displayReport();

    return 0;
}