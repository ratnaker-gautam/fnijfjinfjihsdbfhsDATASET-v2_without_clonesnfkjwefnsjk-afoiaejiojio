//MISTRAL-7B DATASET v1.0 Category: Expense Tracker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_NAME_LENGTH 50
#define MAX_USER_NAME_LENGTH 20

struct expense {
    char name[MAX_NAME_LENGTH];
    float amount;
};

struct user {
    char username[MAX_USER_NAME_LENGTH];
    struct expense expenses[MAX_EXPENSES];
    int num_expenses;
};

void init_user(struct user *user) {
    strcpy(user->username, "");
    user->num_expenses = 0;
}

void add_expense(struct user *user, const char *name, float amount) {
    if (user->num_expenses >= MAX_EXPENSES) {
        printf("Error: Max number of expenses reached.\n");
        return;
    }
    strcpy(user->expenses[user->num_expenses].name, name);
    user->expenses[user->num_expenses].amount = amount;
    user->num_expenses++;
}

void display_expenses(const struct user *user) {
    printf("Expenses for %s:\n", user->username);
    for (int i = 0; i < user->num_expenses; i++) {
        printf("%s: %.2f\n", user->expenses[i].name, user->expenses[i].amount);
    }
}

int main() {
    int num_users;
    struct user users[10];

    printf("Enter number of users: ");
    scanf("%d", &num_users);

    for (int i = 0; i < num_users; i++) {
        init_user(&users[i]);
        printf("Enter username for user %d: ", i + 1);
        scanf("%s", users[i].username);
    }

    int choice, user_index;
    char name[MAX_NAME_LENGTH];
    float amount;

    while (1) {
        printf("\n1. Add expense\n2. Display expenses\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter user index: ");
            scanf("%d", &user_index);
            if (user_index < 0 || user_index >= num_users) {
                printf("Error: Invalid user index.\n");
                continue;
            }

            printf("Enter expense name: ");
            scanf("%s", name);
            printf("Enter expense amount: ");
            scanf("%f", &amount);

            add_expense(&users[user_index], name, amount);
        } else if (choice == 2) {
            printf("Enter user index: ");
            scanf("%d", &user_index);
            if (user_index < 0 || user_index >= num_users) {
                printf("Error: Invalid user index.\n");
                continue;
            }

            display_expenses(&users[user_index]);
        } else if (choice != 3) {
            printf("Error: Invalid choice.\n");
        } else {
            break;
        }
    }

    return 0;
}