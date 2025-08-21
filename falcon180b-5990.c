//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 20
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} expense_item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    expense_item items[MAX_ITEMS];
} expense_category;

expense_category categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void add_item(int category_index, char* name, float amount) {
    if (categories[category_index].num_items >= MAX_ITEMS) {
        printf("Error: Too many items.\n");
        return;
    }
    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    categories[category_index].items[categories[category_index].num_items].amount = amount;
    categories[category_index].num_items++;
}

void print_category(int category_index) {
    printf("Category: %s\n", categories[category_index].name);
    for (int i = 0; i < categories[category_index].num_items; i++) {
        printf("- %s: $%.2f\n", categories[category_index].items[i].name, categories[category_index].items[i].amount);
    }
}

void print_all_categories() {
    printf("Expense categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%d. %s\n", i + 1, categories[i].name);
    }
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_category("Transportation");

    add_item(0, "Milk", 3.50);
    add_item(0, "Bread", 2.00);
    add_item(1, "Movie ticket", 10.00);
    add_item(2, "Gas", 30.00);

    int choice;
    do {
        printf("1. View categories\n2. View expenses\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                print_all_categories();
                break;
            case 2: {
                int category_index;
                printf("Enter category number: ");
                scanf("%d", &category_index);
                print_category(category_index);
                break;
            }
            default:
                printf("Exiting...\n");
        }
    } while (choice!= 3);

    return 0;
}