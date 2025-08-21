//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Create a bank record system
    struct BankRecord
    {
        char name[20];
        int account_number;
        double balance;
    } bank_records[100];

    // Initialize the bank records
    for (int i = 0; i < 100; i++)
    {
        bank_records[i].name[0] = '\0';
        bank_records[i].account_number = 0;
        bank_records[i].balance = 0.0;
    }

    // Get the user input
    char user_input[20];
    printf("Enter your name: ");
    scanf("%s", user_input);

    // Search for the user's bank record
    int account_number;
    printf("Enter your account number: ");
    scanf("%d", &account_number);

    // Find the user's bank record
    struct BankRecord *user_record = NULL;
    for (int i = 0; i < 100; i++)
    {
        if (strcmp(bank_records[i].name, user_input) == 0 && bank_records[i].account_number == account_number)
        {
            user_record = &bank_records[i];
            break;
        }
    }

    // If the user's bank record was found, display their information
    if (user_record)
    {
        printf("Name: %s\n", user_record->name);
        printf("Account Number: %d\n", user_record->account_number);
        printf("Balance: %.2lf\n", user_record->balance);
    }
    else
    {
        printf("Error: User's bank record not found.\n");
    }

    return 0;
}