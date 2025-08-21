//MISTRAL-7B DATASET v1.0 Category: Expense Tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    char name[50];
    float amount;
    int category;
    struct Expense *next;
} Expense;

typedef enum {
    FOOD,
    TRANSPORTATION,
    ENTERTAINMENT,
    RENT,
    UTILITIES,
    OTHER
} Category;

Expense *head = NULL;

void addExpense(char *name, float amount, int category) {
    Expense *newExpense = (Expense *)malloc(sizeof(Expense));

    strcpy(newExpense->name, name);
    newExpense->amount = amount;
    newExpense->category = category;
    newExpense->next = head;

    head = newExpense;
}

void displayExpenses() {
    Expense *current = head;

    printf("\n------------------ Expense Tracker ------------------\n");
    printf("| Name             | Amount  | Category |\n");
    printf("--------------------------------------------------\n");

    while (current != NULL) {
        printf("| %-15s | %.2f  | %-10s |\n", current->name, current->amount,
               getCategoryName(current->category));
        current = current->next;
    }

    printf("--------------------------------------------------\n");
}

void getCategoryName(int category) {
    switch (category) {
        case FOOD:
            return ("Food");
        case TRANSPORTATION:
            return ("Transportation");
        case ENTERTAINMENT:
            return ("Entertainment");
        case RENT:
            return ("Rent");
        case UTILITIES:
            return ("Utilities");
        case OTHER:
            return ("Other");
        default:
            return ("Invalid Category");
    }
}

int main() {
    addExpense("Pizza night", 25.5, FOOD);
    addExpense("Gasoline", 30.0, TRANSPORTATION);
    addExpense("Movie tickets", 20.0, ENTERTAINMENT);
    addExpense("Rent payment", 1000.0, RENT);
    addExpense("Electricity bill", 50.0, UTILITIES);
    addExpense("New shoes", 50.0, OTHER);

    displayExpenses();

    return 0;
}