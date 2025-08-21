//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

typedef struct {
    char name[50];
    float income;
    float expenses;
    float savings;
} Person;

typedef struct {
    char category[20];
    float amount;
} Expense;

void printMenu() {
    printf("\n*** PERSONAL FINANCE PLANNER MENU ***\n");
    printf("1. Add Income\n");
    printf("2. Add Expense\n");
    printf("3. View Expenses\n");
    printf("4. View Savings\n");
    printf("5. Save and Quit\n");
}

void addIncome(Person *person, float income) {
    person->income += income;
    printf("Income added successfully.\n");
}

void addExpense(Person *person, Expense *expense) {
    person->expenses += expense->amount;
    strcpy(person->name, expense->category);
    person->savings = person->income - person->expenses;
    printf("Expense added successfully.\n");
}

void viewExpenses(Person person) {
    Expense expenses[100];
    int i = 0;
    float totalExpenses = 0;

    if (person.expenses == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("\n*** EXPENSES ***\n");
    printf("Category\tAmount\n");

    while (i < 100 && person.expenses > 0) {
        Expense currentExpense;
        strcpy(currentExpense.category, person.name);
        currentExpense.amount = person.expenses;
        person.expenses -= currentExpense.amount;
        expenses[i++] = currentExpense;

        printf("%s\t\t%.2f\n", currentExpense.category, currentExpense.amount);
        totalExpenses += currentExpense.amount;
    }

    printf("\nTotal Expenses: %.2f\n", totalExpenses);
}

void viewSavings(Person person) {
    printf("\n*** SAVINGS ***\n");
    printf("Name\t\tSavings\n");
    printf("%s\t\t%.2f\n", person.name, person.savings);
}

int main() {
    srand(time(NULL));
    Person user;
    strcpy(user.name, "John Doe");
    int choice;

    while (true) {
        printMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                float income;
                printf("Enter income amount: ");
                scanf("%f", &income);
                addIncome(&user, income);
                break;
            }
            case 2: {
                Expense expense;
                printf("Enter expense category: ");
                scanf("%s", expense.category);
                printf("Enter expense amount: ");
                scanf("%f", &expense.amount);
                addExpense(&user, &expense);
                break;
            }
            case 3: {
                viewExpenses(user);
                break;
            }
            case 4: {
                viewSavings(user);
                break;
            }
            case 5: {
                printf("Saving and quitting...\n");
                exit(0);
            }
            default: {
                printf("Invalid choice. Please try again.\n");
            }
        }
    }

    return 0;
}