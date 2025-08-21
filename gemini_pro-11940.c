//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct customer {
    char name[50];
    char address[100];
    char phone[20];
    double balance;
} customer;

typedef struct bank {
    customer customers[100];
    int num_customers;
} bank;

bank create_bank() {
    bank b;
    b.num_customers = 0;
    return b;
}

void add_customer(bank *b, customer c) {
    b->customers[b->num_customers++] = c;
}

customer *find_customer(bank *b, char *name) {
    for (int i = 0; i < b->num_customers; i++) {
        if (strcmp(b->customers[i].name, name) == 0) {
            return &b->customers[i];
        }
    }
    return NULL;
}

void deposit(bank *b, char *name, double amount) {
    customer *c = find_customer(b, name);
    if (c == NULL) {
        printf("Customer not found.\n");
    } else {
        c->balance += amount;
    }
}

void withdraw(bank *b, char *name, double amount) {
    customer *c = find_customer(b, name);
    if (c == NULL) {
        printf("Customer not found.\n");
    } else if (c->balance < amount) {
        printf("Insufficient funds.\n");
    } else {
        c->balance -= amount;
    }
}

void print_customer(customer c) {
    printf("Name: %s\n", c.name);
    printf("Address: %s\n", c.address);
    printf("Phone: %s\n", c.phone);
    printf("Balance: %.2f\n", c.balance);
}

void print_bank(bank b) {
    for (int i = 0; i < b.num_customers; i++) {
        print_customer(b.customers[i]);
        printf("\n");
    }
}

int main() {
    bank b = create_bank();
    customer c1 = {"John Doe", "123 Main Street", "555-1212", 1000.00};
    customer c2 = {"Jane Doe", "456 Elm Street", "555-1213", 2000.00};
    add_customer(&b, c1);
    add_customer(&b, c2);
    deposit(&b, "John Doe", 500.00);
    withdraw(&b, "Jane Doe", 100.00);
    print_bank(b);
    return 0;
}