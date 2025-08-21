//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    float balance;
} Account;

typedef struct {
    char name[50];
    int category;
    float amount;
    time_t date;
} Expense;

int main() {
    Account account;
    Expense expenses[MAX_EXPENSES];
    int num_expenses = 0;
    char input[100];
    bool exit = false;

    printf("Welcome to the Expense Tracker!\n");

    // Initialize account
    account.balance = 0.0;
    strcpy(account.name, "My Account");

    // Initialize categories
    int categories[MAX_CATEGORIES] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    while (!exit) {
        printf("\nWhat would you like to do?\n");
        printf("1. Add expense\n2. View expenses\n3. View account balance\n4. Exit\n");
        fgets(input, sizeof(input), stdin);

        int choice = atoi(input);

        switch (choice) {
        case 1:
            if (num_expenses >= MAX_EXPENSES) {
                printf("Maximum number of expenses reached.\n");
            } else {
                printf("Enter expense name: ");
                fgets(input, sizeof(input), stdin);
                strcpy(expenses[num_expenses].name, input);

                printf("Enter expense amount: $");
                fgets(input, sizeof(input), stdin);
                expenses[num_expenses].amount = atof(input);

                printf("Enter expense category (1-%d): ", MAX_CATEGORIES - 1);
                scanf("%d", &expenses[num_expenses].category);

                time_t now = time(NULL);
                expenses[num_expenses].date = now;

                num_expenses++;
            }
            break;

        case 2:
            printf("\nExpenses:\n");
            for (int i = 0; i < num_expenses; i++) {
                printf("%s - $%.2f - %s - %s\n", expenses[i].name, expenses[i].amount,
                        categories[expenses[i].category - 1], ctime(&expenses[i].date));
            }
            break;

        case 3:
            printf("\nAccount Balance: $%.2f\n", account.balance);
            break;

        case 4:
            exit = true;
            break;

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}