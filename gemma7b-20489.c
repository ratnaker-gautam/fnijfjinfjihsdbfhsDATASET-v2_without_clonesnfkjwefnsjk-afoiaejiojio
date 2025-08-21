//Gemma-7B DATASET v1.0 Category: Expense Tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>

struct Expense {
    char name[20];
    int amount;
    struct Expense* next;
};

typedef struct Expense Expense;

int main() {
    Expense* head = NULL;
    char command;

    while (1) {
        printf("Enter command (add/list/exit): ");
        scanf("%c", &command);

        switch (command) {
            case 'a':
                addExpense(&head);
                break;
            case 'l':
                listExpenses(head);
                break;
            case 'e':
                exit(0);
                break;
            default:
                printf("Invalid command.\n");
                break;
        }
    }

    return 0;
}

void addExpense(Expense** head) {
    Expense* newExpense = (Expense*)malloc(sizeof(Expense));

    printf("Enter expense name: ");
    scanf("%s", newExpense->name);

    printf("Enter expense amount: ");
    scanf("%d", &newExpense->amount);

    newExpense->next = *head;
    *head = newExpense;
}

void listExpenses(Expense* head) {
    while (head) {
        printf("%s: %d\n", head->name, head->amount);
        head = head->next;
    }
}