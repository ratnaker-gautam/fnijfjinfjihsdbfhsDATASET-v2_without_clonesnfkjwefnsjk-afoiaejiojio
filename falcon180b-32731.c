//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_DESCRIPTION_LENGTH 50

typedef struct {
    char category[MAX_CATEGORIES][MAX_DESCRIPTION_LENGTH];
    int num_categories;
    char items[MAX_ITEMS][MAX_DESCRIPTION_LENGTH];
    int num_items;
} ExpenseTracker;

ExpenseTracker initExpenseTracker() {
    ExpenseTracker tracker = {0};
    tracker.num_categories = 0;
    tracker.num_items = 0;
    return tracker;
}

void addCategory(ExpenseTracker* tracker, const char* category) {
    int i = 0;
    while (i < tracker->num_categories && tracker->category[i][0]!= '\0') {
        i++;
    }
    strcpy(tracker->category[i], category);
    tracker->num_categories++;
}

void addItem(ExpenseTracker* tracker, const char* category, const char* item) {
    int i = 0;
    while (i < tracker->num_items && tracker->items[i][0]!= '\0') {
        i++;
    }
    strcpy(tracker->items[i], item);
    tracker->num_items++;
}

void printCategories(ExpenseTracker tracker) {
    int i = 0;
    while (i < tracker.num_categories) {
        printf("%s\n", tracker.category[i]);
        i++;
    }
}

void printItems(ExpenseTracker tracker, const char* category) {
    int i = 0;
    while (i < tracker.num_items) {
        if (strcmp(tracker.items[i], category) == 0) {
            printf("%s\n", tracker.items[i]);
        }
        i++;
    }
}

int main() {
    ExpenseTracker tracker = initExpenseTracker();
    addCategory(&tracker, "Food");
    addCategory(&tracker, "Clothing");
    addCategory(&tracker, "Entertainment");
    addItem(&tracker, "Food", "Groceries");
    addItem(&tracker, "Food", "Eating Out");
    addItem(&tracker, "Clothing", "Shoes");
    addItem(&tracker, "Clothing", "Clothes");
    addItem(&tracker, "Entertainment", "Movies");
    addItem(&tracker, "Entertainment", "Video Games");
    printCategories(tracker);
    printItems(tracker, "Food");
    printItems(tracker, "Clothing");
    printItems(tracker, "Entertainment");
    return 0;
}