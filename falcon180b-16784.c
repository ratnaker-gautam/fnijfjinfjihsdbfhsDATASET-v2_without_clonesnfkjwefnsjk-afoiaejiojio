//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum budget for the month
#define MAX_BUDGET 5000

// Define the budget categories
enum budget_category {
    FOOD = 1,
    HOUSING,
    UTILITIES,
    TRANSPORTATION,
    ENTERTAINMENT,
    SAVINGS,
    OTHER
};

// Define the budget structure
typedef struct budget {
    char name[50];
    enum budget_category category;
    double amount;
} Budget;

// Function to generate a random budget category
enum budget_category generate_random_category() {
    enum budget_category category;
    int random_number = rand() % 6;

    switch(random_number) {
        case 0:
            category = FOOD;
            break;
        case 1:
            category = HOUSING;
            break;
        case 2:
            category = UTILITIES;
            break;
        case 3:
            category = TRANSPORTATION;
            break;
        case 4:
            category = ENTERTAINMENT;
            break;
        case 5:
            category = SAVINGS;
            break;
        default:
            category = OTHER;
            break;
    }

    return category;
}

// Function to generate a random budget amount
double generate_random_amount() {
    double amount;
    amount = rand() % MAX_BUDGET;
    return amount;
}

// Function to print the budget
void print_budget(Budget budget) {
    printf("Category: %s\nAmount: $%.2f\n\n", budget.name, budget.amount);
}

// Function to generate a budget plan
void generate_budget_plan() {
    int i;
    double total_budget = 0;

    // Set the seed for the random number generator
    srand(time(NULL));

    // Generate the budget categories and amounts
    Budget budget[5];
    for(i = 0; i < 5; i++) {
        budget[i].category = generate_random_category();
        budget[i].amount = generate_random_amount();
        total_budget += budget[i].amount;
    }

    // Print the budget plan
    printf("Monthly Budget Plan\n");
    printf("===================\n");
    printf("Total Budget: $%.2f\n\n", total_budget);

    for(i = 0; i < 5; i++) {
        print_budget(budget[i]);
    }
}

int main() {
    generate_budget_plan();
    return 0;
}