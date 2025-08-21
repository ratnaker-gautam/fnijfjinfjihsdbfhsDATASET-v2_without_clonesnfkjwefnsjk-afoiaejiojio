//GPT-4o-mini DATASET v1.0 Category: Password management ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Maximum limits
#define MAX_ACCOUNTS 100
#define MAX_LENGTH 50

// Structure to hold account information
typedef struct {
    char username[MAX_LENGTH];
    char password[MAX_LENGTH];
} Account;

// Function prototypes
void addAccount(Account accounts[], int *count);
void viewAccounts(const Account accounts[], int count);
void deleteAccount(Account accounts[], int *count);
void saveAccounts(const Account accounts[], int count);
void loadAccounts(Account accounts[], int *count);

int main() {
    Account accounts[MAX_ACCOUNTS];
    int count = 0;
    int option;

    loadAccounts(accounts, &count);

    do {
        printf("\n===== Password Management System =====\n");
        printf("1. Add Account\n");
        printf("2. View Accounts\n");
        printf("3. Delete Account\n");
        printf("4. Save & Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &option);
        getchar(); // Consume newline character

        switch (option) {
            case 1:
                addAccount(accounts, &count);
                break;
            case 2:
                viewAccounts(accounts, count);
                break;
            case 3:
                deleteAccount(accounts, &count);
                break;
            case 4:
                saveAccounts(accounts, count);
                printf("Saving accounts... Exiting.\n");
                break;
            default:
                printf("Invalid option! Try again.\n");
                break;
        }
    } while (option != 4);
    
    return 0;
}

// Function to add a new account
void addAccount(Account accounts[], int *count) {
    if (*count >= MAX_ACCOUNTS) {
        printf("Account limit reached!\n");
        return;
    }
    
    printf("Enter Username: ");
    fgets(accounts[*count].username, MAX_LENGTH, stdin);
    strtok(accounts[*count].username, "\n"); // Remove newline
    
    printf("Enter Password: ");
    fgets(accounts[*count].password, MAX_LENGTH, stdin);
    strtok(accounts[*count].password, "\n"); // Remove newline
    
    (*count)++;
    printf("Account added successfully!\n");
}

// Function to view all accounts
void viewAccounts(const Account accounts[], int count) {
    if (count == 0) {
        printf("No accounts available.\n");
        return;
    }
    
    printf("===== Accounts =====\n");
    for (int i = 0; i < count; i++) {
        printf("Account %d:\n", i + 1);
        printf("Username: %s\n", accounts[i].username);
        printf("Password: %s\n", accounts[i].password);
        printf("--------------------\n");
    }
}

// Function to delete an account
void deleteAccount(Account accounts[], int *count) {
    if (*count == 0) {
        printf("No accounts to delete.\n");
        return;
    }

    int index;
    printf("Enter account number to delete (1-%d): ", *count);
    scanf("%d", &index);
    getchar(); // Consume newline
    index--; // Indexing from 0

    if (index < 0 || index >= *count) {
        printf("Invalid account number!\n");
        return;
    }

    // Shift accounts left
    for (int i = index; i < *count - 1; i++) {
        accounts[i] = accounts[i + 1];
    }

    (*count)--;
    printf("Account deleted successfully!\n");
}

// Function to save accounts to a file
void saveAccounts(const Account accounts[], int count) {
    FILE *file = fopen("accounts.txt", "w");
    if (file == NULL) {
        printf("Error saving accounts!\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s:%s\n", accounts[i].username, accounts[i].password);
    }

    fclose(file);
    printf("Accounts saved successfully to 'accounts.txt'.\n");
}

// Function to load accounts from a file
void loadAccounts(Account accounts[], int *count) {
    FILE *file = fopen("accounts.txt", "r");
    if (file == NULL) {
        *count = 0; // No file found, initialize count to 0
        return;
    }
    
    while (fscanf(file, "%49[^:]:%49[^\n]\n", accounts[*count].username, accounts[*count].password) != EOF) {
        (*count)++;
        if (*count >= MAX_ACCOUNTS) {
            printf("Maximum accounts limit reached while loading.\n");
            break;
        }
    }

    fclose(file);
    printf("Accounts loaded successfully! %d accounts found.\n", *count);
}