//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store expense information
typedef struct {
    char description[50];
    float amount;
} Expense;

// Define an array to store expenses
Expense expenses[10];

// Function to add an expense
void add_expense(char *description, float amount) {
    int index = 0;
    while (index < 10 && expenses[index].amount != 0) {
        index++;
    }
    if (index < 10) {
        strcpy(expenses[index].description, description);
        expenses[index].amount = amount;
    } else {
        printf("Error: cannot add more than 10 expenses.\n");
    }
}

// Function to calculate the total expenses
float total_expenses() {
    float total = 0;
    for (int i = 0; i < 10; i++) {
        total += expenses[i].amount;
    }
    return total;
}

// Function to display all expenses
void display_expenses() {
    for (int i = 0; i < 10; i++) {
        printf("%s: $%.2f\n", expenses[i].description, expenses[i].amount);
    }
}

int main() {
    // Add some expenses
    add_expense("Groceries", 20.50);
    add_expense("Rent", 1000.00);
    add_expense("Car Insurance", 50.00);
    add_expense("Gas", 30.00);

    // Display all expenses
    display_expenses();

    // Calculate the total expenses
    float total = total_expenses();
    printf("Total expenses: $%.2f\n", total);

    return 0;
}