//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure to store a single expense item
typedef struct Expense {
    char *description;          // Description of the expense
    float amount;               // Amount of the expense
    struct Expense *next;      // Pointer to the next expense item
} Expense;

// Function to create a new expense item
Expense *newExpense(char *description, float amount) {
    Expense *expense = (Expense *)malloc(sizeof(Expense));
    if (expense == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for new expense item.\n");
        exit(1);
    }
    expense->description = strdup(description);
    if (expense->description == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for expense description.\n");
        exit(1);
    }
    expense->amount = amount;
    expense->next = NULL;
    return expense;
}

// Function to add a new expense item to the end of the list
void addExpense(Expense **head, Expense *expense) {
    if (*head == NULL) {
        *head = expense;
    } else {
        Expense *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = expense;
    }
}

// Function to print the list of expense items
void printExpenses(Expense *head) {
    Expense *current = head;
    while (current != NULL) {
        printf("%s: $%.2f\n", current->description, current->amount);
        current = current->next;
    }
}

// Function to free the memory allocated for the list of expense items
void freeExpenses(Expense *head) {
    Expense *current = head;
    while (current != NULL) {
        Expense *next = current->next;
        free(current->description);
        free(current);
        current = next;
    }
}

// Main function
int main() {
    // Create a new expense list
    Expense *head = NULL;

    // Add some sample expense items to the list
    addExpense(&head, newExpense("Groceries", 100.00));
    addExpense(&head, newExpense("Gas", 50.00));
    addExpense(&head, newExpense("Rent", 1200.00));
    addExpense(&head, newExpense("Utilities", 200.00));

    // Print the list of expense items
    printf("Expense Items:\n");
    printExpenses(head);

    // Free the memory allocated for the list of expense items
    freeExpenses(head);

    return 0;
}