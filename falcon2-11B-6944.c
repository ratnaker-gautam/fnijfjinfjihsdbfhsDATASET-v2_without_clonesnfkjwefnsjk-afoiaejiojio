//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Expense {
    char description[100];
    double amount;
    struct Expense* next;
};

struct Expense* head = NULL;

void add_expense(struct Expense* list, char* description, double amount) {
    struct Expense* new_expense = (struct Expense*) malloc(sizeof(struct Expense));
    if (new_expense == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        return;
    }
    strcpy(new_expense->description, description);
    new_expense->amount = amount;
    new_expense->next = NULL;
    if (head == NULL) {
        head = new_expense;
    } else {
        struct Expense* current = head;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_expense;
    }
}

void print_expenses() {
    struct Expense* current = head;
    while (current!= NULL) {
        printf("%s - $%.2f\n", current->description, current->amount);
        current = current->next;
    }
}

void main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        char description[100];
        sprintf(description, "Expense %d", i+1);
        double amount = rand() % 100 + 1;
        add_expense(head, description, amount);
    }
    print_expenses();
}