//Falcon-180B DATASET v1.0 Category: Data mining ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_ITEMS_PER_TRANSACTION 10
#define NUM_ITEMS 5
#define NUM_TRANSACTIONS 5000
#define NUM_CUSTOMERS 1000

typedef struct {
    char name[20];
    int id;
} Customer;

typedef struct {
    char name[20];
    int price;
} Item;

typedef struct {
    Customer customer;
    Item items[MAX_ITEMS_PER_TRANSACTION];
    int num_items;
} Transaction;

void generate_data(Transaction transactions[], int num_transactions) {
    Customer customers[NUM_CUSTOMERS];
    Item items[NUM_ITEMS];
    int i, j, k;

    // Initialize customer names and IDs
    for (i = 0; i < NUM_CUSTOMERS; i++) {
        sprintf(customers[i].name, "Customer %d", i+1);
        customers[i].id = i+1;
    }

    // Initialize item names and prices
    for (i = 0; i < NUM_ITEMS; i++) {
        sprintf(items[i].name, "Item %d", i+1);
        items[i].price = i+1;
    }

    // Generate transactions
    for (i = 0; i < num_transactions; i++) {
        transactions[i].customer = customers[rand() % NUM_CUSTOMERS];
        transactions[i].num_items = rand() % MAX_ITEMS_PER_TRANSACTION + 1;

        for (j = 0; j < transactions[i].num_items; j++) {
            k = rand() % NUM_ITEMS;
            transactions[i].items[j] = items[k];
        }
    }
}

void print_transactions(Transaction transactions[], int num_transactions) {
    int i, j;

    for (i = 0; i < num_transactions; i++) {
        printf("Transaction %d:\n", i+1);
        printf("Customer: %s (%d)\n", transactions[i].customer.name, transactions[i].customer.id);

        for (j = 0; j < transactions[i].num_items; j++) {
            printf("Item: %s ($%d)\n", transactions[i].items[j].name, transactions[i].items[j].price);
        }

        printf("\n");
    }
}

int main() {
    Transaction transactions[NUM_TRANSACTIONS];
    generate_data(transactions, NUM_TRANSACTIONS);
    print_transactions(transactions, NUM_TRANSACTIONS);

    return 0;
}