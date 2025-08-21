//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: Linus Torvalds
/*
 * Expense Tracker
 *
 * By Linus Torvalds
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

struct Expense {
    char category[32];
    float amount;
};

struct ExpenseTracker {
    struct Expense entries[MAX_ENTRIES];
    int num_entries;
};

void add_expense(struct ExpenseTracker *tracker, char *category, float amount) {
    if (tracker->num_entries >= MAX_ENTRIES) {
        printf("Error: too many expenses\n");
        return;
    }

    struct Expense *entry = &tracker->entries[tracker->num_entries++];
    strcpy(entry->category, category);
    entry->amount = amount;
}

void print_expense_tracker(struct ExpenseTracker *tracker) {
    printf("Expense Tracker\n");
    printf("--------------\n");
    for (int i = 0; i < tracker->num_entries; i++) {
        struct Expense *entry = &tracker->entries[i];
        printf("%s: $%.2f\n", entry->category, entry->amount);
    }
}

int main() {
    struct ExpenseTracker tracker;
    tracker.num_entries = 0;

    add_expense(&tracker, "Groceries", 100.00);
    add_expense(&tracker, "Gas", 30.00);
    add_expense(&tracker, "Rent", 1200.00);

    print_expense_tracker(&tracker);

    return 0;
}