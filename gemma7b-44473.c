//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define the Personal Finance Planner structure
typedef struct PersonalFinancePlanner {
    char name[50];
    int age;
    double income;
    double expenses;
    double savings;
    double investments;
} PersonalFinancePlanner;

// Function to calculate the total assets of a Personal Finance Planner
double calculateTotalAssets(PersonalFinancePlanner *planner) {
    return planner->savings + planner->investments;
}

// Function to calculate the total liabilities of a Personal Finance Planner
double calculateTotalLiabilities(PersonalFinancePlanner *planner) {
    return 0; // Assuming there are no liabilities in this example
}

// Function to calculate the net worth of a Personal Finance Planner
double calculateNetWorth(PersonalFinancePlanner *planner) {
    return calculateTotalAssets(planner) - calculateTotalLiabilities(planner);
}

int main() {
    // Create a Personal Finance Planner structure
    PersonalFinancePlanner planner;

    // Initialize the Personal Finance Planner structure
    strcpy(planner.name, "John Doe");
    planner.age = 30;
    planner.income = 50000;
    planner.expenses = 20000;
    planner.savings = 10000;
    planner.investments = 50000;

    // Calculate the total assets, total liabilities, and net worth of the Personal Finance Planner
    double totalAssets = calculateTotalAssets(&planner);
    double totalLiabilities = calculateTotalLiabilities(&planner);
    double netWorth = calculateNetWorth(&planner);

    // Print the total assets, total liabilities, and net worth of the Personal Finance Planner
    printf("Total Assets: $%f\n", totalAssets);
    printf("Total Liabilities: $%f\n", totalLiabilities);
    printf("Net Worth: $%f\n", netWorth);

    return 0;
}