//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITEMS 100
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    float amount;
} Item;

typedef struct {
    char name[50];
    int num_items;
    Item items[MAX_ITEMS];
} Category;

Category categories[MAX_CATEGORIES];
int num_categories = 0;

void add_category(char* name) {
    num_categories++;
    strcpy(categories[num_categories-1].name, name);
    categories[num_categories-1].num_items = 0;
}

void add_item(int category_index, char* name, float amount) {
    categories[category_index].items[categories[category_index].num_items++] = (Item) {
       .name = name,
       .amount = amount
    };
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: ", categories[i].name);
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("%s %.2f\n", categories[i].items[j].name, categories[i].items[j].amount);
        }
    }
}

int main() {
    add_category("Income");
    add_item(0, "Salary", 5000);
    add_item(0, "Bonus", 1000);

    add_category("Expenses");
    add_item(1, "Rent", 2000);
    add_item(1, "Food", 1000);
    add_item(1, "Utilities", 500);

    add_category("Savings");
    add_item(2, "Emergency Fund", 500);
    add_item(2, "Retirement", 1000);

    print_categories();

    return 0;
}