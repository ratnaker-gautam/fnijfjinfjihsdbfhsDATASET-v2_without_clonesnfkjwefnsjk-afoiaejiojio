//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000
#define MAX_TRANSACTIONS 10000

typedef struct {
    char name[50];
    int id;
} Category;

typedef struct {
    char name[100];
    int id;
    int category_id;
} Item;

typedef struct {
    int id;
    char date[20];
    char description[200];
    double amount;
    int category_id;
    int item_id;
} Transaction;

int num_categories = 0;
Category categories[MAX_CATEGORIES];

int num_items = 0;
Item items[MAX_ITEMS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].id = num_categories + 1;
    num_categories++;
}

void add_item(char* name, int category_id) {
    strcpy(items[num_items].name, name);
    items[num_items].id = num_items + 1;
    items[num_items].category_id = category_id;
    num_items++;
}

void add_transaction(char* date, char* description, double amount, int category_id, int item_id) {
    strcpy(transactions[num_transactions].date, date);
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].category_id = category_id;
    transactions[num_transactions].item_id = item_id;
    num_transactions++;
}

int main() {
    // Add categories
    add_category("Food");
    add_category("Clothing");
    add_category("Entertainment");

    // Add items
    add_item("Groceries", 1);
    add_item("Restaurant", 1);
    add_item("Clothes", 2);
    add_item("Movies", 3);

    // Add transactions
    add_transaction("2021-01-01", "Groceries at Walmart", 50.00, 1, -1);
    add_transaction("2021-01-05", "Dinner at Olive Garden", 75.00, 1, 1);
    add_transaction("2021-01-10", "New shirt at Macy's", 25.00, 2, -1);
    add_transaction("2021-01-15", "Movie tickets", 20.00, 3, -1);

    // Print transactions by category
    printf("Transactions by category:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i].name);
        for (int j = 0; j < num_transactions; j++) {
            if (transactions[j].category_id == i + 1) {
                printf("- %s ($%.2f)\n", transactions[j].description, transactions[j].amount);
            }
        }
        printf("\n");
    }

    // Print transactions by item
    printf("Transactions by item:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s:\n", items[i].name);
        for (int j = 0; j < num_transactions; j++) {
            if (transactions[j].item_id == i + 1) {
                printf("- %s ($%.2f)\n", transactions[j].description, transactions[j].amount);
            }
        }
        printf("\n");
    }

    return 0;
}