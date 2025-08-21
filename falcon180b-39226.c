//Falcon-180B DATASET v1.0 Category: Password management ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_USERNAME 20
#define MAX_PASSWORD 50

typedef struct {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
} account;

void create_account(account *acc) {
    printf("Enter username: ");
    scanf("%s", acc->username);
    printf("Enter password: ");
    scanf("%s", acc->password);
    printf("Account created successfully!\n\n");
}

int login(account accounts[MAX_ACCOUNTS], char *username, char *password) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (strcmp(accounts[i].username, username) == 0 && strcmp(accounts[i].password, password) == 0) {
            return i;
        }
    }
    return -1;
}

void view_accounts(account accounts[MAX_ACCOUNTS]) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        printf("%d. Username: %s\n", i+1, accounts[i].username);
    }
}

int main() {
    account accounts[MAX_ACCOUNTS];
    int choice, i;

    for (i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].username[0] = '\0';
        accounts[i].password[0] = '\0';
    }

    while (1) {
        printf("\nPassword Manager\n");
        printf("1. Create account\n2. Login\n3. View accounts\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter account number (1-%d): ", MAX_ACCOUNTS-1);
                scanf("%d", &i);
                if (accounts[i].username[0] == '\0') {
                    create_account(&accounts[i]);
                } else {
                    printf("Account already exists.\n");
                }
                break;
            case 2:
                printf("Enter username: ");
                scanf("%s", accounts[0].username);
                printf("Enter password: ");
                scanf("%s", accounts[0].password);
                int acc_num = login(accounts, accounts[0].username, accounts[0].password);
                if (acc_num == -1) {
                    printf("Invalid credentials.\n");
                } else {
                    printf("Account found! Account number: %d\n", acc_num+1);
                }
                break;
            case 3:
                view_accounts(accounts);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}