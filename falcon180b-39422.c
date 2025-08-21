//Falcon-180B DATASET v1.0 Category: Password management ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_USERNAME 50
#define MAX_PASSWORD 100

typedef struct {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
} account;

void add_account(account *accounts, int num_accounts) {
    printf("Enter username: ");
    scanf("%s", accounts[num_accounts].username);
    printf("Enter password: ");
    scanf("%s", accounts[num_accounts].password);
    num_accounts++;
}

int login(account *accounts, int num_accounts) {
    printf("Enter username: ");
    char username[MAX_USERNAME];
    scanf("%s", username);
    printf("Enter password: ");
    char password[MAX_PASSWORD];
    scanf("%s", password);
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].username, username) == 0 && strcmp(accounts[i].password, password) == 0) {
            return 1;
        }
    }
    return 0;
}

void view_accounts(account *accounts, int num_accounts) {
    printf("Username\t\tPassword\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s\t\t%s\n", accounts[i].username, accounts[i].password);
    }
}

int main() {
    account accounts[MAX_ACCOUNTS];
    int num_accounts = 0;

    while (1) {
        printf("1. Add account\n2. Login\n3. View accounts\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (num_accounts >= MAX_ACCOUNTS) {
                    printf("Maximum accounts reached.\n");
                    break;
                }
                add_account(accounts, num_accounts);
                num_accounts++;
                break;
            case 2:
                int logged_in = login(accounts, num_accounts);
                if (logged_in) {
                    printf("Logged in successfully.\n");
                } else {
                    printf("Invalid username or password.\n");
                }
                break;
            case 3:
                view_accounts(accounts, num_accounts);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}