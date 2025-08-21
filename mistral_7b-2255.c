//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30
#define MAX_DESC_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESC_LENGTH];
    float amount;
    int category;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Item items[MAX_ITEMS];
} Category;

Category categories[MAX_CATEGORIES];
float totalIncome = 0.0, totalExpenses = 0.0, totalBalance = 0.0;

void initCategories() {
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        strcpy(categories[i].name, "Unknown");
        for (int j = 0; j < MAX_ITEMS; j++) {
            categories[i].items[j].amount = 0.0;
            categories[i].items[j].category = -1;
        }
    }
}

void addItem(int categoryIndex, const char* name, const char* description, float amount) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (categories[categoryIndex].items[i].amount == 0.0 && categories[categoryIndex].items[i].category == -1) {
            strcpy(categories[categoryIndex].items[i].name, name);
            strcpy(categories[categoryIndex].items[i].description, description);
            categories[categoryIndex].items[i].amount = amount;
            categories[categoryIndex].items[i].category = categoryIndex;
            break;
        }
    }
}

void printCategory(int categoryIndex) {
    printf("\n%s Category:\n", categories[categoryIndex].name);
    printf("------------------------\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (categories[categoryIndex].items[i].category == categoryIndex) {
            printf("| %s            | %s         | %10.2f |\n", categories[categoryIndex].items[i].name, categories[categoryIndex].items[i].description, categories[categoryIndex].items[i].amount);
            totalExpenses += categories[categoryIndex].items[i].amount;
        }
    }
}

void printTotal() {
    printf("\nTotal Income: %10.2f", totalIncome);
    printf("\nTotal Expenses: %10.2f", totalExpenses);
    totalBalance = totalIncome - totalExpenses;
    printf("\nTotal Balance: %10.2f", totalBalance);
}

int main() {
    initCategories();

    strcpy(categories[0].name, "Income");
    addItem(0, "Salary", "Monthly salary", 3000.0);
    addItem(0, "Bonus", "Yearly bonus", 5000.0);
    addItem(0, "Rent", "Monthly rent", -1000.0);
    addItem(0, "Groceries", "Monthly groceries", -500.0);
    addItem(1, "Electricity", "Monthly electricity bill", -150.0);
    addItem(1, "Water", "Monthly water bill", -50.0);
    addItem(1, "Gas", "Monthly gas bill", -100.0);

    printCategory(0);
    printCategory(1);
    printTotal();

    return 0;
}