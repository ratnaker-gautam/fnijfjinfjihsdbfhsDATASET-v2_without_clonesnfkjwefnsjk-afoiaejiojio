//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent an expense
typedef struct expense {
    char *description;  // Description of the expense
    double amount;       // Amount of the expense
    struct expense *next;  // Pointer to the next expense in the list
} expense;

// Function to create a new expense
expense *create_expense(char *description, double amount) {
    // Allocate memory for the new expense
    expense *new_expense = (expense *)malloc(sizeof(expense));

    // Check if memory was allocated successfully
    if (new_expense == NULL) {
        printf("Error: Could not allocate memory for new expense.\n");
        return NULL;
    }

    // Initialize the new expense
    new_expense->description = strdup(description);
    new_expense->amount = amount;
    new_expense->next = NULL;

    // Return the new expense
    return new_expense;
}

// Function to add an expense to the list
void add_expense(expense **head, expense *new_expense) {
    // Check if the head of the list is NULL
    if (*head == NULL) {
        *head = new_expense;
        return;
    }

    // Traverse the list to find the last expense
    expense *last_expense = *head;
    while (last_expense->next != NULL) {
        last_expense = last_expense->next;
    }

    // Add the new expense to the end of the list
    last_expense->next = new_expense;
}

// Function to print the list of expenses
void print_expenses(expense *head) {
    // Traverse the list and print each expense
    expense *current_expense = head;
    while (current_expense != NULL) {
        printf("Description: %s\n", current_expense->description);
        printf("Amount: %.2f\n\n", current_expense->amount);
        current_expense = current_expense->next;
    }
}

// Function to free the memory allocated for the list of expenses
void free_expenses(expense *head) {
    // Traverse the list and free each expense
    expense *current_expense = head;
    while (current_expense != NULL) {
        expense *next_expense = current_expense->next;
        free(current_expense->description);
        free(current_expense);
        current_expense = next_expense;
    }
}

// Main function
int main() {
    // Create a new head of the list
    expense *head = NULL;

    // Add some expenses to the list
    add_expense(&head, create_expense("Groceries", 100.00));
    add_expense(&head, create_expense("Gas", 50.00));
    add_expense(&head, create_expense("Entertainment", 25.00));

    // Print the list of expenses
    print_expenses(head);

    // Free the memory allocated for the list of expenses
    free_expenses(head);

    return 0;
}