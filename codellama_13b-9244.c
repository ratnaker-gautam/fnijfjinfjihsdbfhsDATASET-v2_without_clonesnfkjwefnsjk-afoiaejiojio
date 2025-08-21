//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: distributed
/*
 * Distributed Expense Tracker
 *
 * Description: A program that allows multiple users to track their expenses and
 *             share their expenses with each other in a distributed system.
 *
 * Compile: gcc -o expense_tracker expense_tracker.c
 * Run: ./expense_tracker
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// User structure
typedef struct {
    char name[20];
    int expenses[10];
} User;

// Expense structure
typedef struct {
    int id;
    int amount;
} Expense;

// Global variables
Expense expenses[10];
User users[10];
int num_users = 0;
int num_expenses = 0;

// Function prototypes
void add_user(char *name);
void add_expense(int id, int amount);
void print_expenses();

int main() {
    // Add users
    add_user("Alice");
    add_user("Bob");
    add_user("Charlie");

    // Add expenses
    add_expense(1, 10);
    add_expense(2, 20);
    add_expense(3, 30);

    // Print expenses
    print_expenses();

    return 0;
}

// Add a user to the system
void add_user(char *name) {
    User user;
    strcpy(user.name, name);
    users[num_users++] = user;
}

// Add an expense to the system
void add_expense(int id, int amount) {
    Expense expense;
    expense.id = id;
    expense.amount = amount;
    expenses[num_expenses++] = expense;
}

// Print the expenses of all users
void print_expenses() {
    for (int i = 0; i < num_users; i++) {
        printf("%s:\n", users[i].name);
        for (int j = 0; j < num_expenses; j++) {
            if (expenses[j].id == users[i].name) {
                printf("  %d: %d\n", expenses[j].id, expenses[j].amount);
            }
        }
    }
}