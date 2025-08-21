//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: automated
#include <stdio.h>
#include <stdlib.h>

// Define the structure of the personal finance planner
typedef struct {
    char name[50];
    int age;
    int income;
    int expenses;
    int savings;
} PersonalFinancePlanner;

// Function to initialize the planner with default values
void initializePlanner(PersonalFinancePlanner *planner) {
    strcpy(planner->name, "John Doe");
    planner->age = 30;
    planner->income = 5000;
    planner->expenses = 4000;
    planner->savings = 1000;
}

// Function to display the planner details
void displayPlanner(PersonalFinancePlanner planner) {
    printf("Name: %s\n", planner.name);
    printf("Age: %d\n", planner.age);
    printf("Income: $%d\n", planner.income);
    printf("Expenses: $%d\n", planner.expenses);
    printf("Savings: $%d\n", planner.savings);
}

// Function to update the planner details
void updatePlanner(PersonalFinancePlanner *planner, int age, int income, int expenses, int savings) {
    planner->age = age;
    planner->income = income;
    planner->expenses = expenses;
    planner->savings = savings;
}

// Function to calculate the net income
int calculateNetIncome(PersonalFinancePlanner planner) {
    return planner.income - planner.expenses;
}

// Function to calculate the percentage of savings
float calculateSavingsPercentage(PersonalFinancePlanner planner) {
    return ((float)planner.savings / planner.income) * 100;
}

// Function to calculate the time to reach a savings goal
int calculateTimeToReachSavingsGoal(PersonalFinancePlanner planner, int goal) {
    float monthlySavings = (planner.savings - goal) / 12;
    return (int)((goal - planner.savings) / monthlySavings);
}

int main() {
    // Initialize the planner
    PersonalFinancePlanner planner;
    initializePlanner(&planner);

    // Display the planner details
    displayPlanner(planner);

    // Update the planner details
    updatePlanner(&planner, 35, 6000, 4500, 1500);

    // Display the updated planner details
    displayPlanner(planner);

    // Calculate the net income
    int netIncome = calculateNetIncome(planner);
    printf("Net Income: $%d\n", netIncome);

    // Calculate the percentage of savings
    float savingsPercentage = calculateSavingsPercentage(planner);
    printf("Savings Percentage: %.2f%%\n", savingsPercentage);

    // Calculate the time to reach a savings goal
    int timeToReachGoal = calculateTimeToReachSavingsGoal(planner, 10000);
    printf("Time to Reach Savings Goal of $10,000: %d months\n", timeToReachGoal);

    return 0;
}