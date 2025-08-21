//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 50
#define MAX_NAME_LEN 100
#define MAX_AMOUNT_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char category[MAX_NAME_LEN];
    double amount;
} Item;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_items;
    Item items[MAX_ITEMS];
} Category;

Category categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    num_categories++;
    strcpy(categories[num_categories-1].name, name);
    categories[num_categories-1].num_items = 0;
}

void add_item(char* name, char* category, double amount) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category) == 0) {
            strcpy(categories[i].items[categories[i].num_items].name, name);
            strcpy(categories[i].items[categories[i].num_items].category, category);
            categories[i].items[categories[i].num_items].amount = amount;
            categories[i].num_items++;
            break;
        }
    }
}

void print_categories() {
    int i;
    for (i = 0; i < num_categories; i++) {
        printf("Category: %s\n", categories[i].name);
        printf("-------------------------------------------------\n");
        int j;
        for (j = 0; j < categories[i].num_items; j++) {
            printf("Item: %s\n", categories[i].items[j].name);
            printf("Category: %s\n", categories[i].items[j].category);
            printf("Amount: $%.2f\n", categories[i].items[j].amount);
            printf("\n");
        }
        printf("-------------------------------------------------\n");
    }
}

int main() {
    add_category("Income");
    add_category("Expenses");
    add_item("Salary", "Income", 5000.00);
    add_item("Rent", "Expenses", 1000.00);
    add_item("Groceries", "Expenses", 200.00);
    print_categories();
    return 0;
}