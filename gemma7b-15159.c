//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 255

void print_menu(void)
{
    printf("\nPlease select an option:");
    printf("\n1. View Accounts");
    printf("\n2. Add Account");
    printf("\n3. Transfer Funds");
    printf("\n4. Exit");
    printf("\nEnter your selection:");
}

int main(void)
{
    char name[MAX_NAME_LENGTH];
    int account_number;
    double balance;

    // Initialize accounts
    account_number = 1001;
    strcpy(name, "John Doe");
    balance = 1000.0;

    // Main loop
    while (1)
    {
        print_menu();

        int selection = scanf("%d", "");

        switch (selection)
        {
            case 1:
                printf("Account name: %s\n", name);
                printf("Account number: %d\n", account_number);
                printf("Balance: %.2lf\n", balance);
                break;

            case 2:
                printf("Enter account name:");
                scanf("%s", name);

                printf("Enter account number:");
                account_number = scanf("%d", "");

                printf("Enter initial balance:");
                balance = scanf("%lf", "");

                // Add account
                break;

            case 3:
                printf("Enter source account number:");
                account_number = scanf("%d", "");

                printf("Enter destination account number:");
                account_number = scanf("%d", "");

                printf("Enter transfer amount:");
                double transfer_amount = scanf("%lf", "");

                // Transfer funds
                break;

            case 4:
                printf("Thank you for using the Personal Finance Planner.\n");
                exit(0);
                break;

            default:
                printf("Invalid selection.\n");
                break;
        }
    }

    return 0;
}