//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

// Function to add two numbers
int add(int a, int b) {
    return a + b;
}

// Function to subtract two numbers
int subtract(int a, int b) {
    return a - b;
}

// Function to multiply two numbers
int multiply(int a, int b) {
    return a * b;
}

// Function to divide two numbers
int divide(int a, int b) {
    if (b == 0) {
        printf("Cannot divide by zero\n");
        exit(0);
    }
    return a / b;
}

// Function to calculate the total amount of money
int calculateTotalAmount(int* budget, int numBudgetItems, int* amounts) {
    int totalAmount = 0;
    for (int i = 0; i < numBudgetItems; i++) {
        totalAmount += amounts[i];
    }
    return totalAmount;
}

// Function to print the budget
void printBudget(int* budget, int numBudgetItems, int* amounts) {
    printf("Budget: ");
    for (int i = 0; i < numBudgetItems; i++) {
        printf("%d ", budget[i]);
    }
    printf("\n");

    printf("Amounts: ");
    for (int i = 0; i < numBudgetItems; i++) {
        printf("%d ", amounts[i]);
    }
    printf("\n");
}

int main() {
    // Example budget
    int budget[] = {1000, 500, 200, 300};
    int numBudgetItems = sizeof(budget) / sizeof(budget[0]);
    int amounts[] = {500, 200, 300, 100};

    // Calculate total amount
    int totalAmount = calculateTotalAmount(budget, numBudgetItems, amounts);

    // Print budget
    printBudget(budget, numBudgetItems, amounts);

    // Calculate savings
    int savings = subtract(totalAmount, 1000);

    // Print savings
    printf("Savings: %d\n", savings);

    return 0;
}