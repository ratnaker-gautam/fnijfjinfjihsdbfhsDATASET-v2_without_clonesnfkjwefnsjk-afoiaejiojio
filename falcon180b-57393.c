//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNT_NAME_LENGTH 50
#define MAX_ACCOUNT_NUMBERS_LENGTH 20
#define MAX_TRANSACTION_DESCRIPTION_LENGTH 100
#define MAX_TRANSACTION_AMOUNT_LENGTH 20
#define MAX_CATEGORY_NAME_LENGTH 50
#define MAX_CATEGORY_NUMBERS_LENGTH 20
#define MAX_REPORT_NAME_LENGTH 50
#define MAX_REPORT_NUMBERS_LENGTH 20
#define MAX_REPORT_DATE_LENGTH 20

typedef struct {
    char name[MAX_ACCOUNT_NAME_LENGTH];
    char numbers[MAX_ACCOUNT_NUMBERS_LENGTH];
} Account;

typedef struct {
    char name[MAX_TRANSACTION_DESCRIPTION_LENGTH];
    char numbers[MAX_TRANSACTION_AMOUNT_LENGTH];
} Transaction;

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    char numbers[MAX_CATEGORY_NUMBERS_LENGTH];
} Category;

typedef struct {
    char name[MAX_REPORT_NAME_LENGTH];
    char numbers[MAX_REPORT_NUMBERS_LENGTH];
    char date[MAX_REPORT_DATE_LENGTH];
} Report;

int main() {
    Account account;
    Transaction transaction;
    Category category;
    Report report;

    // Initialize variables
    strcpy(account.name, "Checking Account");
    strcpy(account.numbers, "1234567890");

    strcpy(transaction.name, "Grocery Shopping");
    strcpy(transaction.numbers, "50.00");

    strcpy(category.name, "Food");
    strcpy(category.numbers, "1000");

    strcpy(report.name, "Monthly Expenses");
    strcpy(report.numbers, "202110");
    strcpy(report.date, "2021-10-01");

    // Print variables
    printf("Account Name: %s\n", account.name);
    printf("Account Numbers: %s\n", account.numbers);

    printf("Transaction Name: %s\n", transaction.name);
    printf("Transaction Amount: $%.2f\n", atof(transaction.numbers));

    printf("Category Name: %s\n", category.name);
    printf("Category Numbers: %s\n", category.numbers);

    printf("Report Name: %s\n", report.name);
    printf("Report Numbers: %s\n", report.numbers);
    printf("Report Date: %s\n", report.date);

    return 0;
}