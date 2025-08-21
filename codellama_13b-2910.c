//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: genius
/*
* Expense Tracker
* A genius-style example program in C
*
* This program allows users to track their expenses and
* view a summary of their spending over time.
*/

#include <stdio.h>
#include <stdlib.h>

// Define a struct to store an expense entry
typedef struct {
    int id;
    char* category;
    float amount;
    char* date;
} Expense;

// Define an array to store expense entries
Expense entries[100];
int num_entries = 0;

// Function to add a new expense entry
void add_expense(char* category, float amount, char* date) {
    // Create a new expense entry
    Expense entry;
    entry.id = num_entries + 1;
    entry.category = category;
    entry.amount = amount;
    entry.date = date;

    // Add the entry to the array
    entries[num_entries] = entry;
    num_entries++;
}

// Function to view the summary of expenses
void view_summary() {
    // Print the header
    printf("ID\tCategory\tAmount\tDate\n");

    // Print the expense entries
    for (int i = 0; i < num_entries; i++) {
        printf("%d\t%s\t%f\t%s\n", entries[i].id, entries[i].category, entries[i].amount, entries[i].date);
    }
}

// Function to view the total expenses
void view_total() {
    // Initialize the total to 0
    float total = 0;

    // Add up the amounts of all the expenses
    for (int i = 0; i < num_entries; i++) {
        total += entries[i].amount;
    }

    // Print the total
    printf("Total: %f\n", total);
}

int main() {
    // Add some sample expenses
    add_expense("Groceries", 25.50, "2022-01-01");
    add_expense("Gas", 30.50, "2022-01-02");
    add_expense("Rent", 1200.00, "2022-01-03");

    // View the summary of expenses
    view_summary();

    // View the total expenses
    view_total();

    return 0;
}