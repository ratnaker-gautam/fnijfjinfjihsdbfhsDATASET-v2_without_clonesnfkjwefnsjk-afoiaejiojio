//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: configurable
#include <stdio.h>
#include <string.h>

#define NUM_ACCOUNTS 3

typedef struct { char name[50]; int age; double currentBalance; } Account;
typedef struct { double annualIncome, savingsGoal, currentSavings, monthlySavings, savingsRate; } PersonalFinance;

void calculateSavings(double annualIncome, double savingsGoal, double* currentSavings, double* monthlySavings, double* savingsRate) {
    double yearsToSave, totalSavingsNeeded;

    totalSavingsNeeded = savingsGoal;
    yearsToSave = totalSavingsNeeded / annualIncome;

    *currentSavings = 0;
    *monthlySavings = annualIncome / NUM_ACCOUNTS;

    for (int i = 0; i < (int)yearsToSave * 12; i++) {
        *currentSavings += *monthlySavings;
        *monthlySavings += (*monthlySavings * 0.05); // 5% annual increase
    }

    *savingsRate = (*currentSavings / totalSavingsNeeded) * 100;
}

int main() {
    Account accounts[NUM_ACCOUNTS];
    PersonalFinance personalFinance;

    strcpy(accounts[0].name, "Checking Account");
    accounts[0].age = 0;
    accounts[0].currentBalance = 1000.0;

    strcpy(accounts[1].name, "Savings Account 1");
    accounts[1].age = 0;
    accounts[1].currentBalance = 5000.0;

    strcpy(accounts[2].name, "Savings Account 2");
    accounts[2].age = 0;
    accounts[2].currentBalance = 2000.0;

    personalFinance.annualIncome = 50000.0;
    personalFinance.savingsGoal = 200000.0;

    calculateSavings(personalFinance.annualIncome, personalFinance.savingsGoal, &personalFinance.currentSavings, &personalFinance.monthlySavings, &personalFinance.savingsRate);

    printf("Annual Income: %.2f\n", personalFinance.annualIncome);
    printf("Savings Goal: %.2f\n", personalFinance.savingsGoal);
    printf("Current Savings: %.2f\n", personalFinance.currentSavings);
    printf("Monthly Savings: %.2f\n", personalFinance.monthlySavings);
    printf("Savings Rate: %.2f%%\n", personalFinance.savingsRate);

    printf("\nAccount Details:\n");
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        printf("Name: %s\n", accounts[i].name);
        printf("Current Balance: %.2f\n", accounts[i].currentBalance);
    }

    return 0;
}