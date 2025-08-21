//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

struct Account {
    int accountNumber;
    char name[50];
    float balance;
};

struct Transaction {
    int accountNumber;
    char type;
    float amount;
    char date[10];
};

void createAccount(struct Account* account) {
    printf("Enter account holder's name: ");
    scanf("%s", account->name);
    printf("Enter initial balance: ");
    scanf("%f", &account->balance);
    account->accountNumber = rand() % 100000;
}

void deposit(struct Account* account, float amount) {
    account->balance += amount;
    printf("\nDeposit of %.2f made to account %d.\n", amount, account->accountNumber);
}

void withdraw(struct Account* account, float amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
        printf("\nWithdrawal of %.2f made from account %d.\n", amount, account->accountNumber);
    } else {
        printf("\nInsufficient balance in account %d.\n", account->accountNumber);
    }
}

void checkBalance(struct Account* account) {
    printf("\nCurrent balance in account %d is %.2f.\n", account->accountNumber, account->balance);
}

void createTransaction(struct Transaction* transaction) {
    printf("Enter account number: ");
    scanf("%d", &transaction->accountNumber);
    printf("Enter transaction type (D/W): ");
    scanf(" %c", &transaction->type);
    if (transaction->type == 'D') {
        printf("Enter deposit amount: ");
        scanf("%f", &transaction->amount);
        strcpy(transaction->date, "Deposit");
    } else if (transaction->type == 'W') {
        printf("Enter withdrawal amount: ");
        scanf("%f", &transaction->amount);
        strcpy(transaction->date, "Withdrawal");
    }
}

void displayTransactions(struct Transaction* transactions, int size) {
    printf("\nTransactions for account %d:\n", transactions[0].accountNumber);
    for (int i = 0; i < size; i++) {
        printf("\n%s %.2f %s\n", transactions[i].date, transactions[i].amount, (transactions[i].type == 'D'? "Deposit" : "Withdrawal"));
    }
}

int main() {
    struct Account account;
    createAccount(&account);

    int choice;
    while (1) {
        printf("\n1. Deposit\n2. Withdraw\n3. Check Balance\n4. View Transactions\n5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("\nEnter deposit amount: ");
            scanf("%f", &account.balance);
            deposit(&account, account.balance);
            break;
        case 2:
            printf("\nEnter withdrawal amount: ");
            scanf("%f", &account.balance);
            withdraw(&account, account.balance);
            break;
        case 3:
            checkBalance(&account);
            break;
        case 4:
            struct Transaction transactions[100];
            int size = 0;
            printf("\nEnter number of transactions (maximum 100): ");
            scanf("%d", &size);
            for (int i = 0; i < size; i++) {
                createTransaction(&transactions[i]);
            }
            displayTransactions(transactions, size);
            break;
        case 5:
            exit(0);
        default:
            printf("\nInvalid choice. Try again.\n");
        }
    }

    return 0;
}