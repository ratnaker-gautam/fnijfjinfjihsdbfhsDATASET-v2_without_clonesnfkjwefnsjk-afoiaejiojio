//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: happy
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//Defining structure for bank account
typedef struct account{
    int accountNumber;
    char name[50];
    char address[100];
    int balance;
}Account;

//Defining structure for bank
typedef struct bank{
    char name[50];
    int numberOfAccounts;
    Account accounts[100];
}Bank;

//Function to add account to bank
void addAccount(Bank* bank, Account account){
    strcpy(bank->accounts[bank->numberOfAccounts].name, account.name);
    strcpy(bank->accounts[bank->numberOfAccounts].address, account.address);
    bank->accounts[bank->numberOfAccounts].accountNumber = account.accountNumber;
    bank->accounts[bank->numberOfAccounts].balance = account.balance;
    bank->numberOfAccounts++;
}

//Function to display all accounts in bank
void displayAccounts(Bank bank){
    printf("\nList of Accounts:\n");
    for(int i=0; i<bank.numberOfAccounts; i++){
        printf("\nAccount Number: %d\n", bank.accounts[i].accountNumber);
        printf("Name: %s\n", bank.accounts[i].name);
        printf("Address: %s\n", bank.accounts[i].address);
        printf("Balance: %d\n", bank.accounts[i].balance);
        printf("\n");
    }
}

//Function to deposit money into account
void depositMoney(Bank* bank, int accountNumber, int amount){
    for(int i=0; i<bank->numberOfAccounts; i++){
        if(bank->accounts[i].accountNumber == accountNumber){
            bank->accounts[i].balance += amount;
            printf("\nAmount deposited successfully!");
            break;
        }
    }
}

//Function to withdraw money from account
void withdrawMoney(Bank* bank, int accountNumber, int amount){
    for(int i=0; i<bank->numberOfAccounts; i++){
        if(bank->accounts[i].accountNumber == accountNumber){
            if(bank->accounts[i].balance >= amount){
                bank->accounts[i].balance -= amount;
                printf("\nAmount withdrawn successfully!");
            }
            else{
                printf("\nInsufficient balance!");
            }
            break;
        }
    }
}

//Main function
int main(){
    Bank bank;
    strcpy(bank.name, "Happy Bank");
    bank.numberOfAccounts = 0;

    Account account1;
    strcpy(account1.name, "John Doe");
    strcpy(account1.address, "123 Happy Street");
    account1.accountNumber = 1;
    account1.balance = 1000;

    addAccount(&bank, account1);

    displayAccounts(bank);

    depositMoney(&bank, 1, 500);
    withdrawMoney(&bank, 1, 200);

    displayAccounts(bank);

    return 0;
}