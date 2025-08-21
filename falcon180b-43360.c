//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_STOCKS 5
#define MAX_TRANSACTIONS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
    int quantity;
} Stock;

typedef struct {
    char buyerName[MAX_NAME_LENGTH];
    char sellerName[MAX_NAME_LENGTH];
    Stock stock;
    double amount;
} Transaction;

void initStock(Stock* stock, char* name, double price, int quantity) {
    strcpy(stock->name, name);
    stock->price = price;
    stock->quantity = quantity;
}

void printStock(Stock stock) {
    printf("Name: %s\n", stock.name);
    printf("Price: $%.2f\n", stock.price);
    printf("Quantity: %d\n", stock.quantity);
}

void initTransaction(Transaction* transaction, char* buyerName, char* sellerName, Stock stock, double amount) {
    strcpy(transaction->buyerName, buyerName);
    strcpy(transaction->sellerName, sellerName);
    transaction->stock = stock;
    transaction->amount = amount;
}

void printTransaction(Transaction transaction) {
    printf("Buyer: %s\n", transaction.buyerName);
    printf("Seller: %s\n", transaction.sellerName);
    printStock(transaction.stock);
    printf("Amount: $%.2f\n", transaction.amount);
}

int main() {
    Stock stocks[MAX_STOCKS];
    Transaction transactions[MAX_TRANSACTIONS];
    int numStocks = 0;
    int numTransactions = 0;

    initStock(&stocks[numStocks], "Apple", 150.00, 1000);
    numStocks++;

    initStock(&stocks[numStocks], "Google", 1000.00, 500);
    numStocks++;

    initStock(&stocks[numStocks], "Microsoft", 200.00, 2000);
    numStocks++;

    initTransaction(transactions + numTransactions, "Romeo", "Juliet", stocks[0], 50);
    numTransactions++;

    initTransaction(transactions + numTransactions, "Juliet", "Romeo", stocks[1], 25);
    numTransactions++;

    initTransaction(transactions + numTransactions, "Tybalt", "Mercutio", stocks[2], 75);
    numTransactions++;

    for (int i = 0; i < numStocks; i++) {
        printStock(stocks[i]);
    }

    for (int i = 0; i < numTransactions; i++) {
        printTransaction(transactions[i]);
    }

    return 0;
}