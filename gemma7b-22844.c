//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STOCK_NUM 10
#define MAX_TRANSACTION_NUM 20

typedef struct Stock
{
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double marketCap;
} Stock;

typedef struct Transaction
{
    char stockName[20];
    int quantity;
    double pricePerShare;
    double totalCost;
} Transaction;

Stock stocks[MAX_STOCK_NUM];
Transaction transactions[MAX_TRANSACTION_NUM];

void calculateStockChanges()
{
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].change = (stocks[i].currentPrice - stocks[i].previousPrice) / stocks[i].previousPrice * 100;
    }
}

void calculateTransactionCosts()
{
    for (int i = 0; i < MAX_TRANSACTION_NUM; i++)
    {
        transactions[i].totalCost = transactions[i].quantity * transactions[i].pricePerShare;
    }
}

void displayStockSummary()
{
    printf("Stock Summary:\n");
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        printf("%s: $%.2lf, Change: %.2lf%\n", stocks[i].name, stocks[i].currentPrice, stocks[i].change);
    }
}

void displayTransactionSummary()
{
    printf("Transaction Summary:\n");
    for (int i = 0; i < MAX_TRANSACTION_NUM; i++)
    {
        printf("%s, Quantity: %d, Price per Share: $%.2lf, Total Cost: $%.2lf\n", transactions[i].stockName, transactions[i].quantity, transactions[i].pricePerShare, transactions[i].totalCost);
    }
}

int main()
{
    // Initialize stocks and transactions
    for (int i = 0; i < MAX_STOCK_NUM; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].change = 0.0;
        stocks[i].marketCap = 0.0;
    }

    for (int i = 0; i < MAX_TRANSACTION_NUM; i++)
    {
        transactions[i].stockName[0] = '\0';
        transactions[i].quantity = 0;
        transactions[i].pricePerShare = 0.0;
        transactions[i].totalCost = 0.0;
    }

    // Calculate stock changes and transaction costs
    calculateStockChanges();
    calculateTransactionCosts();

    // Display stock and transaction summaries
    displayStockSummary();
    displayTransactionSummary();

    return 0;
}