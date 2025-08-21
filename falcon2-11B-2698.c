//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold expense details
typedef struct Expense {
    char date[20];
    char category[20];
    float amount;
    char description[100];
} Expense;

// Define a structure to hold a list of expenses
typedef struct ExpenseList {
    int size;
    int capacity;
    Expense* list;
} ExpenseList;

// Function to add an expense to the expense list
void addExpense(ExpenseList* expenseList, Expense newExpense) {
    // Check if the expense list is full
    if (expenseList->size == expenseList->capacity) {
        printf("Expense list is full\n");
        return;
    }

    // Add the new expense to the list
    expenseList->list[expenseList->size] = newExpense;
    expenseList->size++;
    printf("Expense added\n");
}

// Function to view all expenses in the expense list
void viewExpenses(ExpenseList* expenseList) {
    int i;
    printf("Expense List:\n");
    for (i = 0; i < expenseList->size; i++) {
        printf("Date: %s, Category: %s, Amount: %.2f, Description: %s\n", 
               expenseList->list[i].date, expenseList->list[i].category, 
               expenseList->list[i].amount, expenseList->list[i].description);
    }
}

// Function to delete an expense from the expense list
void deleteExpense(ExpenseList* expenseList, int index) {
    // Check if the expense list is empty or if the index is out of bounds
    if (expenseList->size <= index || index < 0) {
        printf("Invalid index\n");
        return;
    }

    // Delete the expense from the list
    for (int i = index; i < expenseList->size - 1; i++) {
        expenseList->list[i] = expenseList->list[i + 1];
    }
    expenseList->size--;
    printf("Expense deleted\n");
}

int main() {
    ExpenseList expenseList;

    // Initialize the expense list
    expenseList.size = 0;
    expenseList.capacity = 10;
    expenseList.list = (Expense*)malloc(expenseList.capacity * sizeof(Expense));

    // Add a dummy expense to the list
    Expense dummyExpense;
    strcpy(dummyExpense.date, "01/01/2022");
    strcpy(dummyExpense.category, "Groceries");
    dummyExpense.amount = 100.0;
    strcpy(dummyExpense.description, "Milk, Bread, Eggs");
    expenseList.list[0] = dummyExpense;
    expenseList.size++;

    while (1) {
        char choice;

        // Prompt the user for input
        printf("Enter a choice:\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Delete Expense\n");
        printf("4. Exit\n");

        // Read the user's choice
        scanf(" %c", &choice);

        // Process the user's choice
        if (choice == '1') {
            Expense newExpense;
            printf("Enter the date (YYYY/MM/DD): ");
            fgets(newExpense.date, sizeof(newExpense.date), stdin);
            printf("Enter the category: ");
            fgets(newExpense.category, sizeof(newExpense.category), stdin);
            printf("Enter the amount: ");
            scanf("%f", &newExpense.amount);
            printf("Enter the description: ");
            fgets(newExpense.description, sizeof(newExpense.description), stdin);
            addExpense(&expenseList, newExpense);
        } else if (choice == '2') {
            viewExpenses(&expenseList);
        } else if (choice == '3') {
            int index;
            printf("Enter the index of the expense to delete (0-%d): ", expenseList.size - 1);
            scanf("%d", &index);
            deleteExpense(&expenseList, index);
        } else if (choice == '4') {
            break;
        } else {
            printf("Invalid choice\n");
        }
    }

    free(expenseList.list);
    return 0;
}