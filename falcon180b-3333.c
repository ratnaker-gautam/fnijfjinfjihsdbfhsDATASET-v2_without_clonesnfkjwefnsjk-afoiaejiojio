//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPANIES 100
#define MAX_STOCKS 1000
#define MAX_TRANSACTIONS 100000

typedef struct {
    char name[20];
    char symbol[10];
    float price;
    int volume;
} Stock;

typedef struct {
    char name[50];
    int numStocks;
    Stock stocks[MAX_STOCKS];
} Company;

typedef struct {
    char buyer[50];
    char seller[50];
    Stock stock;
    float amount;
    float totalPrice;
} Transaction;

Company companies[MAX_COMPANIES];
Transaction transactions[MAX_TRANSACTIONS];
int numCompanies = 0;
int numTransactions = 0;

void addCompany() {
    numCompanies++;
}

void removeCompany(int index) {
    numCompanies--;
}

void addTransaction() {
    numTransactions++;
}

void removeTransaction(int index) {
    numTransactions--;
}

int main() {
    int choice;
    char input[100];

    while(1) {
        printf("1. Add Company\n2. Remove Company\n3. Add Transaction\n4. Remove Transaction\n5. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter company name: ");
                scanf("%s", input);
                addCompany();
                break;
            case 2:
                printf("Enter company name: ");
                scanf("%s", input);
                removeCompany(atoi(input));
                break;
            case 3:
                printf("Enter buyer name: ");
                scanf("%s", input);
                printf("Enter seller name: ");
                scanf("%s", input);
                printf("Enter stock symbol: ");
                scanf("%s", input);
                printf("Enter amount: ");
                scanf("%f", &transactions[numTransactions].amount);
                transactions[numTransactions].totalPrice = transactions[numTransactions].amount * companies[atoi(input)].stocks[atoi(input)].price;
                strcpy(transactions[numTransactions].buyer, input);
                strcpy(transactions[numTransactions].seller, input);
                strcpy(transactions[numTransactions].stock.symbol, input);
                addTransaction();
                break;
            case 4:
                printf("Enter transaction index: ");
                scanf("%d", &choice);
                removeTransaction(choice);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}