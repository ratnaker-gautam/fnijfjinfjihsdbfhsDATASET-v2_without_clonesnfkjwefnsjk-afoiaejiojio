//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Stocks 10
#define MAX_Transactions 20

typedef struct Stock
{
    char name[20];
    double currentPrice;
    double previousPrice;
    double change;
} Stock;

typedef struct Transaction
{
    char date[20];
    char time[20];
    char stockName[20];
    int quantity;
    double pricePerShare;
    double totalCost;
} Transaction;

Stock stocks[MAX_Stocks];
Transaction transactions[MAX_Transactions];

void calculateStockChange(Stock *stock)
{
    stock->change = (stock->currentPrice - stock->previousPrice) / stock->previousPrice * 100;
}

void calculateTransactionCost(Transaction *transaction)
{
    transaction->totalCost = transaction->quantity * transaction->pricePerShare;
}

void printStockSummary(Stock *stock)
{
    printf("Stock Name: %s\n", stock->name);
    printf("Current Price: %.2f\n", stock->currentPrice);
    printf("Previous Price: %.2f\n", stock->previousPrice);
    printf("Change: %.2f%%\n", stock->change);
    printf("\n");
}

void printTransactionSummary(Transaction *transaction)
{
    printf("Date: %s\n", transaction->date);
    printf("Time: %s\n", transaction->time);
    printf("Stock Name: %s\n", transaction->stockName);
    printf("Quantity: %d\n", transaction->quantity);
    printf("Price Per Share: %.2f\n", transaction->pricePerShare);
    printf("Total Cost: %.2f\n", transaction->totalCost);
    printf("\n");
}

int main()
{
    // Initialize the stocks and transactions arrays
    for (int i = 0; i < MAX_Stocks; i++)
    {
        stocks[i].name[0] = '\0';
        stocks[i].currentPrice = 0.0;
        stocks[i].previousPrice = 0.0;
        stocks[i].change = 0.0;
    }

    for (int i = 0; i < MAX_Transactions; i++)
    {
        transactions[i].date[0] = '\0';
        transactions[i].time[0] = '\0';
        transactions[i].stockName[0] = '\0';
        transactions[i].quantity = 0;
        transactions[i].pricePerShare = 0.0;
        transactions[i].totalCost = 0.0;
    }

    // Create some sample data
    Stock stock1 = { "Apple", 100.0, 90.0, 10.0 };
    Stock stock2 = { "Microsoft", 200.0, 190.0, 5.0 };

    Transaction transaction1 = { "2023-01-01", "10:00:00", "Apple", 100, 100.0, 10000.0 };
    Transaction transaction2 = { "2023-01-02", "12:00:00", "Microsoft", 50, 200.0, 10000.0 };

    // Calculate the stock changes
    calculateStockChange(&stock1);
    calculateStockChange(&stock2);

    // Calculate the transaction costs
    calculateTransactionCost(&transaction1);
    calculateTransactionCost(&transaction2);

    // Print the stock summary
    printStockSummary(&stock1);
    printStockSummary(&stock2);

    // Print the transaction summary
    printTransactionSummary(&transaction1);
    printTransactionSummary(&transaction2);

    return 0;
}