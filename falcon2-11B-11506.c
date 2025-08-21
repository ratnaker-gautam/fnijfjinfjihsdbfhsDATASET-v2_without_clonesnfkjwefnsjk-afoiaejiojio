//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNT_NUM 1000000
#define MAX_BALANCE 100000000
#define MAX_NAME 50
#define MAX_ADDRESS 50
#define MAX_PHONE 10

typedef struct account {
    int account_number;
    char name[MAX_NAME];
    char address[MAX_ADDRESS];
    char phone[MAX_PHONE];
    int balance;
} account;

account accounts[MAX_ACCOUNT_NUM];
int num_accounts = 0;

void initialize_accounts() {
    int i;
    for (i = 0; i < MAX_ACCOUNT_NUM; i++) {
        accounts[i].account_number = -1;
        accounts[i].name[0] = '\0';
        accounts[i].address[0] = '\0';
        accounts[i].phone[0] = '\0';
        accounts[i].balance = 0;
    }
}

void add_account() {
    int account_number = num_accounts + 1;
    accounts[num_accounts].account_number = account_number;
    strcpy(accounts[num_accounts].name, "New Account");
    strcpy(accounts[num_accounts].address, "");
    strcpy(accounts[num_accounts].phone, "");
    accounts[num_accounts].balance = 0;
    num_accounts++;
}

void delete_account() {
    int i;
    for (i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == -1) {
            break;
        }
    }
    if (i < num_accounts) {
        for (; i < num_accounts - 1; i++) {
            accounts[i].account_number = accounts[i + 1].account_number;
        }
        num_accounts--;
    }
}

void search_account() {
    int i;
    int account_number = -1;
    char name[MAX_NAME];
    char address[MAX_ADDRESS];
    char phone[MAX_PHONE];
    int balance;

    printf("Enter the account number: ");
    scanf("%d", &account_number);

    for (i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            strcpy(name, accounts[i].name);
            strcpy(address, accounts[i].address);
            strcpy(phone, accounts[i].phone);
            balance = accounts[i].balance;
            break;
        }
    }
    if (i < num_accounts) {
        printf("Account Number: %d\n", account_number);
        printf("Name: %s\n", name);
        printf("Address: %s\n", address);
        printf("Phone: %s\n", phone);
        printf("Balance: %d\n", balance);
    } else {
        printf("Account not found\n");
    }
}

void update_account() {
    int i;
    int account_number = -1;
    char name[MAX_NAME];
    char address[MAX_ADDRESS];
    char phone[MAX_PHONE];
    int balance;

    printf("Enter the account number: ");
    scanf("%d", &account_number);

    for (i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            strcpy(name, accounts[i].name);
            strcpy(address, accounts[i].address);
            strcpy(phone, accounts[i].phone);
            balance = accounts[i].balance;
            break;
        }
    }
    if (i < num_accounts) {
        printf("Enter new name: ");
        scanf("%s", name);
        strcpy(accounts[i].name, name);
        printf("Enter new address: ");
        scanf("%s", address);
        strcpy(accounts[i].address, address);
        printf("Enter new phone number: ");
        scanf("%s", phone);
        strcpy(accounts[i].phone, phone);
        printf("Enter new balance: ");
        scanf("%d", &balance);
        accounts[i].balance = balance;
        printf("Account updated successfully\n");
    } else {
        printf("Account not found\n");
    }
}

void deposit() {
    int i;
    int account_number = -1;
    char name[MAX_NAME];
    char address[MAX_ADDRESS];
    char phone[MAX_PHONE];
    int balance;

    printf("Enter the account number: ");
    scanf("%d", &account_number);

    for (i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            strcpy(name, accounts[i].name);
            strcpy(address, accounts[i].address);
            strcpy(phone, accounts[i].phone);
            balance = accounts[i].balance;
            break;
        }
    }
    if (i < num_accounts) {
        printf("Enter deposit amount: ");
        scanf("%d", &balance);
        accounts[i].balance += balance;
        printf("Deposit successful\n");
    } else {
        printf("Account not found\n");
    }
}

void withdraw() {
    int i;
    int account_number = -1;
    char name[MAX_NAME];
    char address[MAX_ADDRESS];
    char phone[MAX_PHONE];
    int balance;

    printf("Enter the account number: ");
    scanf("%d", &account_number);

    for (i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            strcpy(name, accounts[i].name);
            strcpy(address, accounts[i].address);
            strcpy(phone, accounts[i].phone);
            balance = accounts[i].balance;
            break;
        }
    }
    if (i < num_accounts) {
        printf("Enter withdrawal amount: ");
        scanf("%d", &balance);
        if (balance > accounts[i].balance) {
            printf("Insufficient balance\n");
        } else {
            accounts[i].balance -= balance;
            printf("Withdrawal successful\n");
        }
    } else {
        printf("Account not found\n");
    }
}

void transfer() {
    int i;
    int account_number = -1;
    char name[MAX_NAME];
    char address[MAX_ADDRESS];
    char phone[MAX_PHONE];
    int balance;

    printf("Enter the account number of the sender: ");
    scanf("%d", &account_number);

    for (i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            strcpy(name, accounts[i].name);
            strcpy(address, accounts[i].address);
            strcpy(phone, accounts[i].phone);
            balance = accounts[i].balance;
            break;
        }
    }
    if (i < num_accounts) {
        printf("Enter the account number of the receiver: ");
        scanf("%d", &account_number);

        for (; i < num_accounts; i++) {
            if (accounts[i].account_number == account_number) {
                break;
            }
        }
        if (i < num_accounts) {
            printf("Enter transfer amount: ");
            scanf("%d", &balance);
            accounts[i].balance += balance;
            accounts[i - 1].balance -= balance;
            printf("Transfer successful\n");
        } else {
            printf("Account not found\n");
        }
    } else {
        printf("Account not found\n");
    }
}

void display_all_accounts() {
    int i;
    for (i = 0; i < num_accounts; i++) {
        printf("Account Number: %d\n", accounts[i].account_number);
        printf("Name: %s\n", accounts[i].name);
        printf("Address: %s\n", accounts[i].address);
        printf("Phone: %s\n", accounts[i].phone);
        printf("Balance: %d\n", accounts[i].balance);
    }
}

int main() {
    initialize_accounts();

    int choice;
    do {
        printf("\n1. Add Account\n2. Delete Account\n3. Search Account\n4. Update Account\n5. Deposit\n6. Withdraw\n7. Transfer\n8. Display All Accounts\n9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_account();
                break;
            case 2:
                delete_account();
                break;
            case 3:
                search_account();
                break;
            case 4:
                update_account();
                break;
            case 5:
                deposit();
                break;
            case 6:
                withdraw();
                break;
            case 7:
                transfer();
                break;
            case 8:
                display_all_accounts();
                break;
            case 9:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 9);

    return 0;
}