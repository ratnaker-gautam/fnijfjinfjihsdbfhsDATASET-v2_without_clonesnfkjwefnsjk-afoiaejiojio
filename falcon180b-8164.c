//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_STOCKS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    char name[20];
    double price;
    time_t timestamp;
} Stock;

typedef struct {
    char type;
    Stock stock;
    double amount;
    time_t timestamp;
} Transaction;

Stock stocks[MAX_STOCKS];
Transaction transactions[MAX_TRANSACTIONS];
int num_stocks = 0;
int num_transactions = 0;

void add_stock(char* name, double price) {
    strcpy(stocks[num_stocks].name, name);
    stocks[num_stocks].price = price;
    stocks[num_stocks].timestamp = time(NULL);
    num_stocks++;
}

void add_transaction(char type, Stock stock, double amount) {
    strcpy(transactions[num_transactions].stock.name, stock.name);
    transactions[num_transactions].stock.price = stock.price;
    transactions[num_transactions].stock.timestamp = stock.timestamp;
    transactions[num_transactions].type = type;
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].timestamp = time(NULL);
    num_transactions++;
}

void print_stocks() {
    printf("Stocks:\n");
    for (int i = 0; i < num_stocks; i++) {
        printf("%s - $%.2f - %s\n", stocks[i].name, stocks[i].price, ctime(&stocks[i].timestamp));
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%c - %s - $%.2f - %s\n", transactions[i].type, transactions[i].stock.name, transactions[i].amount, ctime(&transactions[i].timestamp));
    }
}

int main() {
    add_stock("AAPL", 150.00);
    add_stock("GOOG", 1000.00);
    add_transaction('B', stocks[0], 10);
    add_transaction('S', stocks[1], 5);
    print_stocks();
    print_transactions();
    return 0;
}