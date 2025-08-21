//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_CATEGORY_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_DATE_LENGTH 10
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char category[MAX_CATEGORY_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    char date[MAX_DATE_LENGTH];
    char amount[MAX_AMOUNT_LENGTH];
} Expense;

int main() {
    int numExpenses = 0;
    Expense expenses[MAX_ITEMS];
    char input[100];

    while(1) {
        printf("Enter expense name: ");
        fgets(input, sizeof(input), stdin);
        strcpy(expenses[numExpenses].name, input);
        printf("Enter expense category: ");
        fgets(input, sizeof(input), stdin);
        strcpy(expenses[numExpenses].category, input);
        printf("Enter expense description: ");
        fgets(input, sizeof(input), stdin);
        strcpy(expenses[numExpenses].description, input);
        printf("Enter expense date (YYYY-MM-DD): ");
        fgets(input, sizeof(input), stdin);
        strcpy(expenses[numExpenses].date, input);
        printf("Enter expense amount: ");
        fgets(input, sizeof(input), stdin);
        strcpy(expenses[numExpenses].amount, input);
        numExpenses++;
        if(numExpenses >= MAX_ITEMS) {
            printf("Maximum number of expenses reached. Exiting...\n");
            break;
        }
    }

    printf("Expenses:\n");
    for(int i = 0; i < numExpenses; i++) {
        printf("Name: %s\nCategory: %s\nDescription: %s\nDate: %s\nAmount: %s\n\n", expenses[i].name, expenses[i].category, expenses[i].description, expenses[i].date, expenses[i].amount);
    }

    return 0;
}