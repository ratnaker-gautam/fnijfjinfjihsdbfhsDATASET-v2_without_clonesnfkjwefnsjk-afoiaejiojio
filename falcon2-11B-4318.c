//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Personal Finance Planner struct
typedef struct {
    char name[50];
    double totalIncome;
    double totalExpenses;
    double savings;
} PersonalFinancePlanner;

// Function to initialize the Personal Finance Planner struct
void initPlanner(PersonalFinancePlanner *planner) {
    strcpy(planner->name, "John Doe");
    planner->totalIncome = 0;
    planner->totalExpenses = 0;
    planner->savings = 0;
}

// Function to add income to the Personal Finance Planner struct
void addIncome(PersonalFinancePlanner *planner, double amount) {
    planner->totalIncome += amount;
}

// Function to add expenses to the Personal Finance Planner struct
void addExpense(PersonalFinancePlanner *planner, double amount) {
    planner->totalExpenses += amount;
}

// Function to calculate savings for the Personal Finance Planner struct
void calculateSavings(PersonalFinancePlanner *planner) {
    planner->savings = planner->totalIncome - planner->totalExpenses;
}

// Function to print the Personal Finance Planner struct
void printPlanner(PersonalFinancePlanner *planner) {
    printf("Name: %s\n", planner->name);
    printf("Total Income: $%.2f\n", planner->totalIncome);
    printf("Total Expenses: $%.2f\n", planner->totalExpenses);
    printf("Savings: $%.2f\n", planner->savings);
}

// Main function
int main() {
    PersonalFinancePlanner johnDoe;
    initPlanner(&johnDoe);

    // Add income
    addIncome(&johnDoe, 1000);

    // Add expenses
    addExpense(&johnDoe, 500);

    // Calculate savings
    calculateSavings(&johnDoe);

    // Print the Personal Finance Planner struct
    printf("Personal Finance Planner for John Doe:\n");
    printPlanner(&johnDoe);

    return 0;
}