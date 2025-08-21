//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_Stocks 10
#define MAX_Transactions 100

typedef struct Stock
{
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
    double totalTransactions;
} Stock;

typedef struct Transaction
{
    char stockName[20];
    double quantity;
    double pricePerShare;
    double totalCost;
    double timestamp;
} Transaction;

Stock stocks[MAX_Stocks];
Transaction transactions[MAX_Transactions];

void initializeStocks()
{
    for (int i = 0; i < MAX_Stocks; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].change = 0.0;
        stocks[i].totalTransactions = 0.0;
    }
}

void initializeTransactions()
{
    for (int i = 0; i < MAX_Transactions; i++)
    {
        transactions[i].stockName[0] = '\0';
        transactions[i].quantity = 0.0;
        transactions[i].pricePerShare = 0.0;
        transactions[i].totalCost = 0.0;
        transactions[i].timestamp = 0.0;
    }
}

void addStock(char* name, double currentPrice, double previousPrice)
{
    for (int i = 0; i < MAX_Stocks; i++)
    {
        if (stocks[i].name[0] == '\0')
        {
            strcpy(stocks[i].name, name);
            stocks[i].currentPrice = currentPrice;
            stocks[i].previousPrice = previousPrice;
            return;
        }
    }

    printf("Error: Maximum number of stocks exceeded.\n");
}

void addTransaction(char* stockName, double quantity, double pricePerShare)
{
    for (int i = 0; i < MAX_Transactions; i++)
    {
        if (transactions[i].stockName[0] == '\0')
        {
            strcpy(transactions[i].stockName, stockName);
            transactions[i].quantity = quantity;
            transactions[i].pricePerShare = pricePerShare;
            transactions[i].totalCost = quantity * pricePerShare;
            transactions[i].timestamp = time(NULL);
            return;
        }
    }

    printf("Error: Maximum number of transactions exceeded.\n");
}

void calculateStockChange()
{
    for (int i = 0; i < MAX_Stocks; i++)
    {
        stocks[i].change = (stocks[i].currentPrice - stocks[i].previousPrice) / stocks[i].previousPrice * 100.0;
    }
}

void printStockList()
{
    printf("List of Stocks:\n");
    for (int i = 0; i < MAX_Stocks; i++)
    {
        if (stocks[i].name[0] != '\0')
        {
            printf("%s: %.2f, %.2f, %.2f%%, %d Transactions\n", stocks[i].name, stocks[i].currentPrice, stocks[i].previousPrice, stocks[i].change, (int)stocks[i].totalTransactions);
        }
    }
}

void printTransactionList()
{
    printf("List of Transactions:\n");
    for (int i = 0; i < MAX_Transactions; i++)
    {
        if (transactions[i].stockName[0] != '\0')
        {
            printf("%s, %.2f, %.2f, %.2f, %lf\n", transactions[i].stockName, transactions[i].quantity, transactions[i].pricePerShare, transactions[i].totalCost, transactions[i].timestamp);
        }
    }
}

int main()
{
    initializeStocks();
    initializeTransactions();

    addStock("ABC", 100.0, 90.0);
    addStock("XYZ", 50.0, 40.0);
    addTransaction("ABC", 10, 105.0);
    addTransaction("XYZ", 5, 55.0);

    calculateStockChange();
    printStockList();
    printTransactionList();

    return 0;
}