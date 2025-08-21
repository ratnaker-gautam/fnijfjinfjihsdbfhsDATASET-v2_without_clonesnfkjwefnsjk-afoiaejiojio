//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: scalable
#include <stdio.h>

// Global variables
int customerCount = 0;
int currentAccountCount = 0;
int savingAccountCount = 0;

void addCustomer() {
    if (customerCount == 0) {
        printf("Welcome to our bank!\n");
    } else {
        printf("Customer count: %d\n", customerCount);
    }

    printf("Please choose an account type:\n");
    printf("1. Current Account\n");
    printf("2. Savings Account\n");

    char choice;
    scanf("%c", &choice);

    switch (choice) {
        case '1':
            addCurrentAccount();
            break;
        case '2':
            addSavingAccount();
            break;
        default:
            printf("Invalid choice.\n");
    }
}

void addCurrentAccount() {
    if (currentAccountCount == 0) {
        printf("You have opened your first current account.\n");
        currentAccountCount++;
    } else {
        printf("Current account count: %d\n", currentAccountCount);
    }
}

void addSavingAccount() {
    if (savingAccountCount == 0) {
        printf("You have opened your first savings account.\n");
        savingAccountCount++;
    } else {
        printf("Saving account count: %d\n", savingAccountCount);
    }
}

int main() {
    addCustomer();
    return 0;
}