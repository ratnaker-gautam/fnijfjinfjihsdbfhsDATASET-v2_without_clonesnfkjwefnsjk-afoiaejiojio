//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    char name[50];
    int balance;
} Customer;

typedef struct {
    int id;
    int account_type;
    int num_of_loans;
    int loan_amount;
} Loan;

void create_customer(Customer *c) {
    srand(time(0));
    c->id = rand() % 1000000;
    strcpy(c->name, "Customer");
    c->balance = rand() % 1000 + 1000;
}

void create_loan(Loan *l) {
    l->id = rand() % 1000000;
    l->account_type = 1;
    l->num_of_loans = rand() % 10 + 1;
    l->loan_amount = rand() % 100000 + 10000;
}

void show_customer(Customer *c) {
    printf("Customer ID: %d\n", c->id);
    printf("Name: %s\n", c->name);
    printf("Balance: %d\n", c->balance);
}

void show_loan(Loan *l) {
    printf("Loan ID: %d\n", l->id);
    printf("Account Type: %d\n", l->account_type);
    printf("Number of Loans: %d\n", l->num_of_loans);
    printf("Loan Amount: %d\n", l->loan_amount);
}

int main() {
    srand(time(0));
    Customer c1, c2;
    Loan l1, l2;

    create_customer(&c1);
    create_customer(&c2);
    create_loan(&l1);
    create_loan(&l2);

    show_customer(&c1);
    show_customer(&c2);
    show_loan(&l1);
    show_loan(&l2);

    return 0;
}