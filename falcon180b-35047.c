//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: standalone
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX 100

struct account{
    char name[20];
    char account_number[20];
    int balance;
};

struct transaction{
    char name[20];
    char account_number[20];
    int amount;
    char type[20];
};

void add_account(struct account accounts[], int *size){
    printf("Enter account name: ");
    scanf("%s", accounts[*size].name);
    printf("Enter account number: ");
    scanf("%s", accounts[*size].account_number);
    accounts[*size].balance = 0;
    (*size)++;
}

void add_transaction(struct transaction transactions[], int *size, struct account accounts[]){
    printf("Enter account name: ");
    scanf("%s", transactions[*size].name);
    printf("Enter account number: ");
    scanf("%s", transactions[*size].account_number);
    printf("Enter transaction type (deposit/withdraw): ");
    scanf("%s", transactions[*size].type);
    if(strcmp(transactions[*size].type, "deposit") == 0){
        printf("Enter transaction amount: ");
        scanf("%d", &transactions[*size].amount);
        for(int i=0; i<*size; i++){
            if(strcmp(transactions[*size].name, accounts[i].name) == 0 && strcmp(transactions[*size].account_number, accounts[i].account_number) == 0){
                accounts[i].balance += transactions[*size].amount;
                break;
            }
        }
    }
    else if(strcmp(transactions[*size].type, "withdraw") == 0){
        printf("Enter transaction amount: ");
        scanf("%d", &transactions[*size].amount);
        for(int i=0; i<*size; i++){
            if(strcmp(transactions[*size].name, accounts[i].name) == 0 && strcmp(transactions[*size].account_number, accounts[i].account_number) == 0){
                if(accounts[i].balance >= transactions[*size].amount){
                    accounts[i].balance -= transactions[*size].amount;
                }
                else{
                    printf("Insufficient balance\n");
                }
                break;
            }
        }
    }
    else{
        printf("Invalid transaction type\n");
    }
    (*size)++;
}

void view_accounts(struct account accounts[], int size){
    printf("Account Name\tAccount Number\tBalance\n");
    for(int i=0; i<size; i++){
        printf("%s\t%s\t%d\n", accounts[i].name, accounts[i].account_number, accounts[i].balance);
    }
}

void main(){
    struct account accounts[MAX];
    int size = 0;
    add_account(accounts, &size);
    while(1){
        printf("1. Add account\n2. Add transaction\n3. View accounts\n4. Exit\n");
        int choice;
        scanf("%d", &choice);
        switch(choice){
            case 1:
                add_account(accounts, &size);
                break;
            case 2:
                struct transaction transactions[MAX];
                int transaction_size = 0;
                add_transaction(transactions, &transaction_size, accounts);
                break;
            case 3:
                view_accounts(accounts, size);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
}