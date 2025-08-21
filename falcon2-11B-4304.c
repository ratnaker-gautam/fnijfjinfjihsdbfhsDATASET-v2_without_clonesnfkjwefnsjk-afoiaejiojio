//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_ITEMS 100

typedef struct {
    char* item_name;
    int price;
} ExpenseItem;

typedef struct {
    ExpenseItem items[MAX_ITEMS];
    int num_items;
} ExpenseTracker;

ExpenseTracker* create_expense_tracker() {
    ExpenseTracker* tracker = malloc(sizeof(ExpenseTracker));
    if (tracker == NULL) {
        fprintf(stderr, "Error: Out of memory.\n");
        exit(1);
    }
    tracker->num_items = 0;
    return tracker;
}

void add_expense_item(ExpenseTracker* tracker, char* item_name, int price) {
    if (tracker->num_items == MAX_ITEMS) {
        fprintf(stderr, "Error: Maximum number of items reached.\n");
        exit(1);
    }
    ExpenseItem* item = &tracker->items[tracker->num_items];
    item->item_name = strdup(item_name);
    item->price = price;
    tracker->num_items++;
}

void delete_expense_tracker(ExpenseTracker* tracker) {
    for (int i = 0; i < tracker->num_items; i++) {
        free(tracker->items[i].item_name);
    }
    free(tracker);
}

void print_expense_tracker(ExpenseTracker* tracker) {
    for (int i = 0; i < tracker->num_items; i++) {
        printf("%s - $%.2f\n", tracker->items[i].item_name, tracker->items[i].price);
    }
}

int main() {
    ExpenseTracker* tracker = create_expense_tracker();
    add_expense_item(tracker, "Groceries", 100);
    add_expense_item(tracker, "Electronics", 200);
    print_expense_tracker(tracker);
    delete_expense_tracker(tracker);
    return 0;
}