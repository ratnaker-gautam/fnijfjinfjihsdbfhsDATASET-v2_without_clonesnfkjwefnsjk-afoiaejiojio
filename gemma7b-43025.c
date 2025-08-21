//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Stocks 10
#define MAX_Transactions 100

typedef struct Stock
{
    char name[50];
    double currentPrice;
    double previousPrice;
    int quantity;
} Stock;

typedef struct Transaction
{
    char date[50];
    char time[50];
    char stockName[50];
    double quantity;
    double pricePerShare;
    double totalCost;
} Transaction;

void displayStockList(Stock *stocks, int numStocks)
{
    for (int i = 0; i < numStocks; i++)
    {
        printf("%s (%.2lf, %.2lf), Q: %d\n", stocks[i].name, stocks[i].currentPrice, stocks[i].previousPrice, stocks[i].quantity);
    }
}

void displayTransactionList(Transaction *transactions, int numTransactions)
{
    for (int i = 0; i < numTransactions; i++)
    {
        printf("%s %s, %s (%.2lf), Q: %d, P: %.2lf, T: %.2lf\n", transactions[i].date, transactions[i].time, transactions[i].stockName, transactions[i].quantity, transactions[i].pricePerShare, transactions[i].totalCost);
    }
}

int main()
{
    Stock stocks[MAX_Stocks] = {"AAPL", 150.0, 145.0, 100, "TSLA", 1000.0, 950.0, 50, "AMZN", 1200.0, 1150.0, 200};
    Transaction transactions[MAX_Transactions] = {"01/01/2023", "09:00", "AAPL", 50, 155.0, 7750.0, "01/02/2023", "10:00", "TSLA", 20, 1020.0, 20400.0, "01/03/2023", "12:00", "AMZN", 10, 1250.0, 12500.0};

    displayStockList(stocks, 3);
    displayTransactionList(transactions, 3);

    return 0;
}