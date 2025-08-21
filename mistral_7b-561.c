//MISTRAL-7B DATASET v1.0 Category: Expense Tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRANSACTIONS 100

typedef struct {
    time_t date;
    char description[50];
    double amount;
} Transaction;

Transaction transactions[MAX_TRANSACTIONS];
int num_transactions = 0;

void init_transactions() {
    transactions[num_transactions++] = (Transaction){
        .date = time(NULL),
        .description = "Salary",
        .amount = 2500.0};
    transactions[num_transactions++] = (Transaction){
        .date = time(NULL),
        .description = "Rent",
        .amount = 1200.0};
    transactions[num_transactions++] = (Transaction){
        .date = time(NULL),
        .description = "Groceries",
        .amount = 150.0};
}

void add_transaction(const char *description, double amount) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Array is full.\n");
        return;
    }

    transactions[num_transactions++] = (Transaction){
        .date = time(NULL),
        .description = description,
        .amount = amount};
}

void delete_transaction(int index) {
    if (index < 0 || index >= num_transactions) {
        printf("Error: Invalid index.\n");
        return;
    }

    num_transactions--;
    memmove(&transactions[index], &transactions[index + 1],
            (num_transactions - index) * sizeof(Transaction));
}

void list_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        printf("%d. %s: %.2f\n", i + 1, transactions[i].description,
               transactions[i].amount);
    }
}

void search_transaction(const char *description) {
    for (int i = 0; i < num_transactions; i++) {
        if (strcmp(transactions[i].description, description) == 0) {
            printf("Found: %s: %.2f\n", transactions[i].description,
                   transactions[i].amount);
            return;
        }
    }

    printf("Error: Transaction not found.\n");
}

int main() {
    init_transactions();

    add_transaction("Gas", 50.0);
    add_transaction("Dinner", 75.0);

    printf("Initial transactions:\n");
    list_transactions();

    search_transaction("Salary");

    delete_transaction(1);

    printf("\nAfter deleting rent:\n");
    list_transactions();

    return 0;
}