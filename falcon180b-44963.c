//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 50
#define MAX_CHAR 100

typedef struct {
    char name[MAX_CHAR];
    double expense;
} item;

typedef struct {
    char name[MAX_CHAR];
    int num_items;
    item items[MAX_ITEMS];
} category;

void add_category(category* cat, char* name) {
    strcpy(cat->name, name);
    cat->num_items = 0;
}

void add_item(item* itm, char* name, double expense) {
    strcpy(itm->name, name);
    itm->expense = expense;
}

void print_category(category* cat) {
    printf("Category: %s\n", cat->name);
    printf("Number of items: %d\n", cat->num_items);
}

void print_item(item* itm) {
    printf("Name: %s\n", itm->name);
    printf("Expense: $%.2f\n", itm->expense);
}

void print_categories(category* cats, int num_cats) {
    printf("Categories:\n");
    for(int i=0; i<num_cats; i++) {
        print_category(&cats[i]);
    }
}

void print_items(item* its, int num_its) {
    printf("Items:\n");
    for(int i=0; i<num_its; i++) {
        print_item(&its[i]);
    }
}

int main() {
    category cats[MAX_CATEGORIES];
    item its[MAX_ITEMS];
    int num_cats = 0, num_its = 0;

    add_category(&cats[num_cats], "Food");
    num_cats++;

    add_category(&cats[num_cats], "Transportation");
    num_cats++;

    add_item(&its[num_its], "Groceries", 100.00);
    num_its++;

    add_item(&its[num_its], "Gas", 50.00);
    num_its++;

    print_categories(cats, num_cats);
    print_items(its, num_its);

    return 0;
}