//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STOCKS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[20];
    float price;
    int quantity;
    time_t timestamp;
} StockTransaction;

void print_transaction(StockTransaction transaction) {
    printf("Name: %s\n", transaction.name);
    printf("Price: $%.2f\n", transaction.price);
    printf("Quantity: %d\n", transaction.quantity);
    printf("Timestamp: %s\n\n", ctime(&transaction.timestamp));
}

void add_transaction(StockTransaction transactions[], int num_transactions, char name[], float price, int quantity) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    strcpy(transactions[num_transactions].name, name);
    transactions[num_transactions].price = price;
    transactions[num_transactions].quantity = quantity;
    transactions[num_transactions].timestamp = time(NULL);

    num_transactions++;
}

int main() {
    StockTransaction transactions[MAX_TRANSACTIONS];
    int num_transactions = 0;

    add_transaction(transactions, num_transactions, "Apple", 150.50, 100);
    add_transaction(transactions, num_transactions, "Google", 1100.75, 50);
    add_transaction(transactions, num_transactions, "Amazon", 3200.25, 25);

    printf("Stock Market Tracker\n");
    printf("=====================\n");

    for (int i = 0; i < num_transactions; i++) {
        print_transaction(transactions[i]);
    }

    return 0;
}