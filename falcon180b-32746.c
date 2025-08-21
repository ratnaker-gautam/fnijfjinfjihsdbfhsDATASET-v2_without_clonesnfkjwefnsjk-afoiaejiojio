//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure for an expense
typedef struct {
    char name[50]; // Name of the expense
    float amount; // Amount of the expense
    int date; // Date of the expense (in YYYY-MM-DD format)
} expense;

// Function to add an expense to the list
void add_expense(expense *list, int index) {
    printf("Enter the name of the expense: ");
    scanf("%s", list[index].name);
    printf("Enter the amount of the expense: ");
    scanf("%f", &list[index].amount);
    printf("Enter the date of the expense (in YYYY-MM-DD format): ");
    scanf("%d", &list[index].date);
}

// Function to display the list of expenses
void display_expenses(expense *list, int count) {
    printf("\nExpense List:\n");
    printf("---------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - $%.2f - %d\n", i+1, list[i].name, list[i].amount, list[i].date);
    }
}

// Function to sort the list of expenses by date
void sort_expenses(expense *list, int count) {
    for (int i = 0; i < count-1; i++) {
        for (int j = i+1; j < count; j++) {
            if (list[i].date > list[j].date) {
                // Swap the expenses if the date of the first one is greater than the second one
                expense temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
}

// Function to calculate the total amount spent
float calculate_total(expense *list, int count) {
    float total = 0;
    for (int i = 0; i < count; i++) {
        total += list[i].amount;
    }
    return total;
}

int main() {
    expense expenses[MAX_EXPENSES]; // Initialize the list of expenses
    int count = 0; // Initialize the number of expenses

    // Loop until the user wants to quit
    while (1) {
        // Display the menu
        printf("\nExpense Tracker Menu:\n");
        printf("1. Add expense\n");
        printf("2. Display expenses\n");
        printf("3. Sort expenses by date\n");
        printf("4. Calculate total amount spent\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");
        int choice;
        scanf("%d", &choice);

        // Perform the chosen operation
        switch (choice) {
            case 1: // Add expense
                if (count >= MAX_EXPENSES) {
                    printf("Cannot add more expenses. List is full.\n");
                } else {
                    add_expense(expenses, count);
                    count++;
                }
                break;
            case 2: // Display expenses
                display_expenses(expenses, count);
                break;
            case 3: // Sort expenses by date
                sort_expenses(expenses, count);
                display_expenses(expenses, count);
                break;
            case 4: // Calculate total amount spent
                float total = calculate_total(expenses, count);
                printf("\nTotal amount spent: $%.2f\n", total);
                break;
            case 5: // Quit
                exit(0);
            default: // Invalid choice
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}