//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: Ada Lovelace
// Ada Lovelace-inspired Expense Tracker

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_DESC_LEN 50
#define MAX_NOTES_LEN 100
#define MAX_EXPENSES 100

// Types
typedef struct {
    char desc[MAX_DESC_LEN];
    char notes[MAX_NOTES_LEN];
    float amount;
    int day;
    int month;
    int year;
} Expense;

// Global Variables
Expense expenses[MAX_EXPENSES];
int num_expenses = 0;

// Functions
void add_expense(char *desc, char *notes, float amount, int day, int month, int year);
void print_expenses();
void sort_expenses();
float calculate_total();

// Main Function
int main() {
    // Add some sample expenses
    add_expense(" groceries ", " fruits, vegetables, bread ", 50.00, 10, 11, 2022);
    add_expense(" rent ", " rent for the month ", 800.00, 1, 12, 2022);
    add_expense(" entertainment ", " Netflix subscription ", 15.00, 15, 12, 2022);

    // Print the expenses
    print_expenses();

    // Sort the expenses by amount
    sort_expenses();

    // Calculate the total expenses
    float total = calculate_total();
    printf("Total expenses: %.2f\n", total);

    return 0;
}

// Function to add an expense
void add_expense(char *desc, char *notes, float amount, int day, int month, int year) {
    // Check if the expense array is full
    if (num_expenses == MAX_EXPENSES) {
        printf("Error: Expense array is full.\n");
        return;
    }

    // Copy the expense data into the array
    strcpy(expenses[num_expenses].desc, desc);
    strcpy(expenses[num_expenses].notes, notes);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].day = day;
    expenses[num_expenses].month = month;
    expenses[num_expenses].year = year;

    // Increment the number of expenses
    num_expenses++;
}

// Function to print the expenses
void print_expenses() {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s %s %f %d/%d/%d\n",
            expenses[i].desc,
            expenses[i].notes,
            expenses[i].amount,
            expenses[i].day,
            expenses[i].month,
            expenses[i].year);
    }
}

// Function to sort the expenses by amount
void sort_expenses() {
    for (int i = 0; i < num_expenses; i++) {
        for (int j = i + 1; j < num_expenses; j++) {
            if (expenses[i].amount > expenses[j].amount) {
                Expense temp = expenses[i];
                expenses[i] = expenses[j];
                expenses[j] = temp;
            }
        }
    }
}

// Function to calculate the total expenses
float calculate_total() {
    float total = 0.0;
    for (int i = 0; i < num_expenses; i++) {
        total += expenses[i].amount;
    }
    return total;
}