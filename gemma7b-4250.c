//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_Stocks 10
#define MAX_Transactions 100

typedef struct Stock
{
    char name[20];
    double price;
    double change;
} Stock;

typedef struct Transaction
{
    Stock stock;
    int quantity;
    double pricePerShare;
    double totalCost;
} Transaction;

void updateStock(Stock *stock, double newPrice)
{
    stock->price = newPrice;
    stock->change = (newPrice - stock->price) / stock->price * 100;
}

void calculateTransactionCost(Transaction *transaction)
{
    transaction->totalCost = transaction->quantity * transaction->pricePerShare;
}

int main()
{
    // Create an array of stocks
    Stock stocks[MAX_Stocks] = {
        {"Apple", 100.0, 0.0},
        {"Microsoft", 90.0, 2.0},
        {"Amazon", 80.0, -1.0},
        {"Google", 70.0, 0.5},
        {"Tesla", 60.0, 3.0},
        {"Oracle", 50.0, -0.2},
        {"IBM", 40.0, 1.0},
        {"Intel", 30.0, -0.5},
        {"Johnson & Johnson", 20.0, 0.0},
        {"Boeing", 15.0, 2.0}
    };

    // Create an array of transactions
    Transaction transactions[MAX_Transactions] = {
        {stocks[0], 100, 102.0, 10200.0},
        {stocks[1], 50, 95.0, 4750.0},
        {stocks[2], 20, 78.0, 1560.0},
        {stocks[3], 75, 72.0, 5400.0},
        {stocks[4], 150, 58.0, 8700.0}
    };

    // Update the stock prices
    updateStock(&stocks[0], 102.5);
    updateStock(&stocks[2], 82.0);
    updateStock(&stocks[4], 62.0);

    // Calculate the transaction costs
    calculateTransactionCost(&transactions[0]);
    calculateTransactionCost(&transactions[2]);

    // Print the updated stock prices and transaction costs
    printf("Updated Stock Prices:\n");
    for (int i = 0; i < MAX_Stocks; i++)
    {
        printf("%s: %.2lf, Change: %.2lf%%\n", stocks[i].name, stocks[i].price, stocks[i].change);
    }

    printf("\nTransaction Costs:\n");
    for (int i = 0; i < MAX_Transactions; i++)
    {
        printf("%s: %d shares, Price Per Share: %.2lf, Total Cost: %.2lf\n", transactions[i].stock.name, transactions[i].quantity, transactions[i].pricePerShare, transactions[i].totalCost);
    }

    return 0;
}