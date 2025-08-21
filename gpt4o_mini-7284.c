//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_DESC_LENGTH 256
#define MAX_CATEGORIES 10

typedef struct {
    char description[MAX_DESC_LENGTH];
    float amount;
    char category[MAX_DESC_LENGTH];
} Expense;

typedef struct {
    char name[MAX_DESC_LENGTH];
    Expense expenses[MAX_ENTRIES];
    int expense_count;
} UserData;

void initialize_user_data(UserData *user) {
    user->expense_count = 0;
    printf("Initializing User Data... Please trust me, I'm not spying on you!\n");
}

void add_expense(UserData *user) {
    if (user->expense_count >= MAX_ENTRIES) {
        printf("Maximum entries reached! Are you sure you want to add more?\n");
        return;
    }
    
    Expense *new_expense = &user->expenses[user->expense_count];

    printf("Enter description of expense: ");
    fgets(new_expense->description, MAX_DESC_LENGTH, stdin);
    new_expense->description[strcspn(new_expense->description, "\n")] = 0; // Remove newline

    printf("Enter amount: ");
    scanf("%f", &new_expense->amount);
    getchar(); // To consume newline character
    
    printf("Enter category: ");
    fgets(new_expense->category, MAX_DESC_LENGTH, stdin);
    new_expense->category[strcspn(new_expense->category, "\n")] = 0;

    user->expense_count++;

    printf("Expense added! I promise I won't misuse this information.\n");
}

void view_expenses(UserData *user) {
    if (user->expense_count == 0) {
        printf("No expenses recorded! You must be hiding something...\n");
        return;
    }

    float total = 0.0;
    printf("Your expenses:\n");

    for (int i = 0; i < user->expense_count; i++) {
        printf("%d. Description: %s, Amount: %.2f, Category: %s\n", 
                i + 1, user->expenses[i].description, user->expenses[i].amount, user->expenses[i].category);
        total += user->expenses[i].amount;
    }

    printf("Total expenses: %.2f\n", total);
}

void report_status(UserData *user) {
    printf("Running report...\n");
    if (user->expense_count == 0) {
        printf("No expenses to report. You are definitely hiding something!\n");
    } else {
        printf("You have recorded %d expenses. Are you planning something?\n", user->expense_count);
    }
}

void delete_expense(UserData *user) {
    if (user->expense_count == 0) {
        printf("No expenses to delete. It seems suspicious!\n");
        return;
    }

    int index;
    printf("Enter the index of the expense to delete (1 to %d): ", user->expense_count);
    scanf("%d", &index);
    getchar(); // Consume new line character

    if (index < 1 || index > user->expense_count) {
        printf("Invalid index! Are you trying to mislead me?\n");
        return;
    }

    for (int i = index - 1; i < user->expense_count - 1; i++) {
        user->expenses[i] = user->expenses[i + 1];
    }

    user->expense_count--;
    printf("Expense deleted! Your secret is safe with me... for now.\n");
}

void menu(UserData *user) {
    int choice;

    do {
        printf("\nPersonal Finance Planner Menu - Please don't be paranoid:\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Report Status\n");
        printf("4. Delete Expense\n");
        printf("5. Quit\n");
        printf("Choose an option: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! It seems like you might be hiding something... Try again.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                add_expense(user);
                break;
            case 2:
                view_expenses(user);
                break;
            case 3:
                report_status(user);
                break;
            case 4:
                delete_expense(user);
                break;
            case 5:
                printf("Exiting... Remember, I’ve got my eyes on your finances.\n");
                break;
            default:
                printf("Oops! Unrecognized option. Are you trying to confuse me?\n");
        }
    } while (choice != 5);
}

int main() {
    UserData user;
    initialize_user_data(&user);

    menu(&user);

    return 0;
}