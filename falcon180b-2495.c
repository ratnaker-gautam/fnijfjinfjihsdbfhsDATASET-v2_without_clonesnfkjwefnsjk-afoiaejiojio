//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char category[MAX_NAME_LEN];
    double amount;
} item;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_items;
    item items[MAX_ITEMS];
} category;

category categories[MAX_CATEGORIES];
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
            categories[i].items[categories[i].num_items].amount = amount;
            categories[i].num_items++;
            return;
        }
    }
    printf("Error: category not found\n");
}

void display_categories() {
    int i;
    printf("Categories:\n");
    for (i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i].name);
    }
}

void display_items(char* category) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category) == 0) {
            printf("Items in %s:\n", category);
            int j;
            for (j = 0; j < categories[i].num_items; j++) {
                printf("%s: $%.2f\n", categories[i].items[j].name, categories[i].items[j].amount);
            }
            break;
        }
    }
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_item("Milk", "Groceries", 3.99);
    add_item("Bread", "Groceries", 2.50);
    add_item("Movie Ticket", "Entertainment", 10.00);
    display_categories();
    display_items("Groceries");
    return 0;
}